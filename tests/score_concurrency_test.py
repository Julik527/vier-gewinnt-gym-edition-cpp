#!/usr/bin/env python3
"""Real subprocess tests for the shared score lock and console interoperability."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
import tempfile


def run(cmd, root, inputs=None):
    result = subprocess.run(
        [str(x) for x in cmd], cwd=root, input=inputs, text=True,
        encoding="utf-8", errors="replace", capture_output=True, timeout=35,
    )
    if result.returncode:
        raise AssertionError(f"{cmd}: {result.returncode}: {result.stderr[-2000:]}")
    return result


def main():
    worker, console = (Path(arg).resolve() for arg in sys.argv[1:])
    with tempfile.TemporaryDirectory(prefix="gym-concurrency-") as tmp:
        root = Path(tmp)
        data = root / "data"
        data.mkdir()
        scores = data / "highscore.txt"
        scores.write_text('"Ada" 10\n"Ben" 3\n', encoding="utf-8")
        lock = subprocess.Popen(
            [str(worker), "--hold-lock"], cwd=root, stdout=subprocess.PIPE,
            stderr=subprocess.PIPE, text=True,
        )
        try:
            with ThreadPoolExecutor(max_workers=1) as pool:
                line = pool.submit(lock.stdout.readline)
                try:
                    assert line.result(timeout=10).strip() == "LOCKED"
                    blocked = subprocess.run(
                        [str(worker), "--worker", "Ada"], cwd=root,
                        capture_output=True, timeout=10,
                    )
                    assert blocked.returncode == 1, blocked.stderr
                    assert scores.read_text(encoding="utf-8") == '"Ada" 10\n"Ben" 3\n'
                finally:
                    lock.kill()
                    lock.wait(timeout=10)
        finally:
            if lock.poll() is None:
                lock.kill()
                lock.wait(timeout=10)
            lock.communicate(timeout=10)
        assert (data / "highscore.txt.lock").is_file()
        commands = "1\n2\nAda\nBen\n1\n7\n2\n7\n3\n7\n4\n0\n0\n"
        with ThreadPoolExecutor(max_workers=6) as pool:
            futures = [
                pool.submit(run, [worker, "--worker", name], root)
                for name in ("Ada", "Ada", "Ben", "Ben")
            ]
            futures += [pool.submit(run, [console], root, commands) for _ in range(2)]
            for future in futures:
                future.result()
        assert scores.read_text(encoding="utf-8") == '"Ada" 52\n"Ben" 43\n'
        corrupt = b'"Ada" 52\n"broken"\n'
        scores.write_bytes(corrupt)
        result = subprocess.run(
            [str(worker), "--worker", "Ada"], cwd=root, capture_output=True, timeout=10,
        )
        assert result.returncode == 1
        assert scores.read_bytes() == corrupt
    print("Concurrent processes, console interoperability, crash-release, contention and corruption: OK.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
