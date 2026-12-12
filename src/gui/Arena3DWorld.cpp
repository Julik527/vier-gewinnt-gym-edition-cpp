/**
 * @file src/gui/Arena3DWorld.cpp
 * @brief Räumliche OpenGL-Welt.
 * @details Implementiert die Methoden der Oberflächenklasse.
 * @par Abhängigkeiten
 * C++17, Arena3D.h.
 * @par Wichtige Randbedingungen
 * Spielregeln und Speicherformate bleiben in den bestehenden Kernklassen.
 */
#include "Arena3D.h"

namespace gym3d_ui {

void Arena3D::renderWorld() {
    const auto size=window_.getSize();
    const unsigned contentW=max(1u,static_cast<unsigned>(size.x*viewport_.size.x));
    const unsigned contentH=max(1u,static_cast<unsigned>(size.y*viewport_.size.y));
    const unsigned vw=max(1u,static_cast<unsigned>(contentW*viewportWidth/W));
    const unsigned vh=max(1u,static_cast<unsigned>(contentH*viewportHeight/H));
    const GLint left=static_cast<GLint>(size.x*viewport_.position.x);
    const GLint bottom=static_cast<GLint>(size.y*viewport_.position.y);
    glViewport(left,bottom,static_cast<GLsizei>(vw),static_cast<GLsizei>(vh));
    glClearDepth(1.0);glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);glEnable(GL_LIGHT0);glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);
    const GLfloat ambient[]={.18f,.23f,.35f,1};
    const GLfloat mainLight[]={.85f,.90f,1.f,1.f};
    const GLfloat fill[]={.24f,.55f,.92f,1};
    const GLfloat pos0[]={-6.f,9.f,12.f,1},pos1[]={8.f,5.f,7.f,1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,mainLight);
    glLightfv(GL_LIGHT0,GL_POSITION,pos0);
    glLightfv(GL_LIGHT1,GL_DIFFUSE,fill);
    glLightfv(GL_LIGHT1,GL_POSITION,pos1);
    const bool demo=page_==Page::Intro||page_==Page::Menu||page_==Page::Names||page_==Page::Help;
    const int rows=demo?6:match_.board().rows();
    const int cols=demo?7:match_.board().columns();
    auto camera=gym3d::adjustedCamera(camera_,rows,cols);
    if(page_==Page::Intro){camera.yaw=.22f+.33f*sin(elapsed_*.68f);camera.pitch=.13f+.08f*sin(elapsed_*.37f);}
    if(page_==Page::Menu) {
        // Subtle camera drift lets the 3D board read as a live scene.
        camera.yaw=.20f+.13f*sin(elapsed_*.26f);
        camera.pitch=.12f+.04f*sin(elapsed_*.19f);
    }
    if(page_==Page::Result)camera.yaw=gym3d::clamp(camera.yaw+.06f*sin(victoryTime_*1.4f),-.8f,.8f);
    cameraGL(camera,vw,vh);
    glClearColor(.035f,.07f,.13f,1);
    // An infinite-grid training platform grounded in real 3D coordinates.
    glDisable(GL_LIGHTING);glLineWidth(1.f);
    glBegin(GL_LINES);glColor3f(.10f,.23f,.37f);
    for(int i=-14;i<=14;i+=2){
        glVertex3f(static_cast<float>(i),-5.9f,-7.f);
        glVertex3f(static_cast<float>(i),-5.9f,7.f);
        glVertex3f(-14.f,-5.9f,static_cast<float>(i)*.5f);
        glVertex3f(14.f,-5.9f,static_cast<float>(i)*.5f);
    }
    glEnd();glEnable(GL_LIGHTING);
    const float width=cols*1.05f,height=rows*1.05f;
    cube(0,-height*.5f-.38f,-.35f,width+1.3f,.23f,.76f,sf::Color(35,89,151));
    cube(0,height*.5f+.38f,-.35f,width+1.3f,.19f,.75f,sf::Color(45,103,167));
    cube(-width*.5f-.33f,0,-.34f,.25f,height+.95f,.78f,sf::Color(44,92,155));
    cube(width*.5f+.33f,0,-.34f,.25f,height+.95f,.78f,sf::Color(44,92,155));
    for(int i=0;i<=cols;++i) {
        const float x=(i-cols*.5f)*1.05f;
        cube(x,0,-.21f,.09f,height,.25f,sf::Color(34,70,119));
    }
    for(int r=0;r<rows;++r)for(int c=0;c<cols;++c) {
        const auto p=gym3d::slot(r,c,rows,cols);
        disc(p.x,p.y,-.35f,.43f,.045f,sf::Color(9,24,43));
        ring(p.x,p.y,.005f,.49f,.43f,sf::Color(44,100,165));
        char symbol='.';
        if(demo) {
            static const array<const char*,6> showcase={{".......",".......",".......","...B...","..RRB..",".RBRBB."}};
            symbol=showcase[static_cast<size_t>(r)][c];
        } else symbol=match_.board().cells()[r][c];
        if(symbol!='.') {
            const sf::Color tint=forSymbol(symbol);
            disc(p.x,p.y,.21f,.39f,.22f,tint);
            ring(p.x,p.y,.34f,.35f,.31f,sf::Color(203,229,250));
            dumbbellRelief(p.x,p.y,.21f);
        }
    }
    // Selected column: pulsing emissive holographic indicator in front of the board.
    if(page_==Page::Playing&&!dropActive_) {
        const auto p=gym3d::slot(0,selected_,rows,cols);
        const float pulse=.5f+.5f*sin(elapsed_*4.6f);
        glDisable(GL_LIGHTING);glLineWidth(3.f);
        ring(p.x,p.y+.72f,.25f,.27f+.035f*pulse,.24f,colors[static_cast<size_t>(match_.current())]);
        glEnable(GL_LIGHTING);
    }
    // Real-world drop: spawn above the top rail and ease to actual Board::nextFreeRow.
    if(dropActive_) {
        const auto p=gym3d::slot(dropRow_,dropCol_,rows,cols);
        const float target=p.y;
        const float y=gym3d::dropHeight(dropTime_,.44f,height*.5f+1.6f,target);
        disc(p.x,y,.23f,.39f,.22f,colors[static_cast<size_t>(dropPlayer_)]);
        dumbbellRelief(p.x,y,.23f);
    }
    if(page_==Page::Result&&!match_.winLine().empty()) {
        glDisable(GL_LIGHTING);
        for(const auto& point:match_.winLine()) {
            const auto p=gym3d::slot(point.first,point.second,rows,cols);
            ring(p.x,p.y,.41f,.48f+.04f*sin(elapsed_*4.f),.43f,green);
        }
        glPointSize(4.5f);
        glBegin(GL_POINTS);
        for(int i=0;i<145;++i) {
            const float seed=static_cast<float>(i);
            const float fall=fmod(victoryTime_*(.5f+fmod(seed,7.f)*.09f)+seed*.071f,1.f);
            const float x=sin(seed*17.73f)*(width*.55f);
            const float y=height*.6f-fall*(height+2.f);
            const float z=.7f+sin(seed*8.31f)*2.1f;
            const auto tint=colors[static_cast<size_t>(i%4)];
            color(tint,1.f,.8f);glVertex3f(x,y,z);
        }
        glEnd();glEnable(GL_LIGHTING);
    }
    glDisable(GL_LIGHTING);glDisable(GL_DEPTH_TEST);
    // Return all OpenGL state to SFML before the 2D interactive HUD.
    glViewport(0,0,static_cast<GLsizei>(size.x),static_cast<GLsizei>(size.y));
}

} // namespace gym3d_ui
