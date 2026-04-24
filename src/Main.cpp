#include <GL/glut.h>
#include <vector>
#include <math.h>
#include <stdlib.h>
#include <sys/time.h>
#include "Planeta.h"
#include "Poeira.h"
#include "Estrela.h"
#include "Fisica.h"

//variaveis para janela
GLfloat fAspect, largura, altura;

//variaveis camera
GLfloat angle, xcamera, ycamera, zcamera, xalvo, yalvo, zalvo;
GLfloat near, far;
bool freecam; //camera livre

//coordenadas esfericas
GLfloat teta, phi, R;

//tempo de atualizacao (milisegundos)
unsigned int tempo = 17;
//tempo de atualizacao (segundos)
double dt = (double)tempo/10000;

//objetos
std::vector<Objeto *> objetos;
int target; //indice planeta que esta olhando
int tipo; //tipo selecionado
bool orbitar; //orbitar a maior massa
enum Tipos{POEIRA = 1, PLANETA = 2, ESTRELA = 3}; //tipo de objeto selecionado para instanciacao

//grid de referencia
bool grid;

//cena de fundo
#define qnt_estrelinhas 1000
float estrelinhas[qnt_estrelinhas][3];

void CriarObjeto(int x, int y, int z){
  double raio, massa, luz, dx = 0, dy = 0, dz = 0;
  int forma;
  
  if(orbitar == true && objetos.size() > 0) CalcularOrbita(objetos, x, y, z, &dx, &dy, &dz);
  
  switch(tipo){
    case POEIRA:
      forma = rand()%2;
      massa = rand() % 199 + 30;
      CriarPoeira(objetos, x, y, z, dx, dy, dz, massa, massa/20, forma);
      break;
    case PLANETA:
      massa = rand() % 9999 + 200;
      CriarPlaneta(objetos, x, y, z, dx, dy, dz, massa, massa/200);
      break;
    case ESTRELA:
      luz = rand()%2+1;
      massa = rand() % 1000000 + 100000;
      CriarEstrela(objetos, x, y, z, dx, dy, dz, massa, massa/2000, luz);
      break;
  }
}

void apagarObjetos(){
  for(int i = 0;i < objetos.size();++i) delete objetos[i];
  target = -1;
  teta = 45;
  phi = 36.5;
  target = -1;
  xalvo = yalvo = zalvo = 0;
  objetos.clear();
}

void GerarEstrelinhas(){
  double a1, a2, t, p;
  
  for(int i = 0; i < qnt_estrelinhas;++i){
    a1 = rand() % 361;
    a2 = rand() % 361;
    
    t = M_PI*(a1/180);
    p = M_PI*(a2/180);
    
    estrelinhas[i][0] = far/2*sin(t)*cos(p);
    estrelinhas[i][1] = far/2*sin(p);
    estrelinhas[i][2] = far/2*cos(t)*cos(p);
  }
}

void DesenharCena(){
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  
  //habilitar transparencia
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  
  //estrelinhas
  glDisable(GL_DEPTH_TEST); //desativa zBuffer
  glColor3f(1.0, 1.0, 1.0);
  glBegin(GL_POINTS);
    for(int i = 0;i < qnt_estrelinhas;++i){ 
      glVertex3d(estrelinhas[i][0]+xcamera, estrelinhas[i][1]+ycamera, estrelinhas[i][2]+zcamera);
    }
  glEnd();
  glEnable(GL_DEPTH_TEST); //ativa zBuffer
  
  //grid de referencia
  if(grid == true){
    double size = 50000;
    glEnable(GL_BLEND); //ativar transparencia
    glBegin(GL_LINES);
      //eixo x
      glColor4f(1,0,0,0.5);
      glVertex3f(-size,0,0);
      glVertex3f(size,0,0);
      
      //eixo y
      glColor4f(0,1,0,0.5);
      glVertex3f(0,-size,0);
      glVertex3f(0,size,0);

      //eixo z
      glColor4f(0,0,1,0.5);
      glVertex3f(0,0,-size);
      glVertex3f(0,0,size);
    glEnd();
    
    //linhas paralelas a z
    glColor4f(0.5,0.5,0.5,0.5);
    glBegin(GL_LINES);
      for(int i = -size;i < size;i+=1000){
        glVertex3d(i, 0, -size);
        glVertex3d(i, 0, size);
      }
    glEnd();
    
    //linhas paralelas a x
    glBegin(GL_LINES);
      for(int i = -size;i < size;i+=1000){
        glVertex3d(-size, 0, i);
        glVertex3d(size, 0, i);
      }
    glEnd();
    glDisable(GL_BLEND); //desativar transparencia
  }
  
  glEnable(GL_LIGHTING); //ativar iluminacao
  //DESENHAR OBJETOS
  for(int i = 0;i < objetos.size();++i){
    objetos[i]->Desenhar();
    objetos[i]->DesenharRastro();
  }
  glDisable(GL_LIGHTING); //desativar iluminacao
  glutSwapBuffers();
}

void Inicializar(){
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f); //cor background
  glEnable(GL_DEPTH_TEST); //ativa zBuffer
  glDepthFunc(GL_LESS);
  glEnable(GL_COLOR_MATERIAL); // Habilita a definição da cor do material a partir da cor corrente
  glShadeModel(GL_SMOOTH);  // modelo de GOURAUD: a cor de cada ponto da primitiva é interpolada a partir dos vértices
  
  // Capacidade de brilho do material
  GLfloat especularidade[4]={1.0, 1.0, 1.0, 1.0}; 
  GLint especMaterial = 100;     
  
  // Define a refletância do material 
  glMaterialfv(GL_FRONT, GL_SPECULAR, especularidade);
  // Define a concentração do brilho
  glMateriali(GL_FRONT, GL_SHININESS, especMaterial);
  
  // Ativa o uso da luz ambiente 
  /*GLfloat luzAmbiente[4]={0.2, 0.2, 0.2, 1.0};   // {R, G, B, alfa}
  glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbiente);*/
  
  //TESTES
  /*CriarEstrela(objetos, 0, 0, 0, 0, 0, 0, 1000000000, 500, 1);
  
  double dx = 0, dy = 0, dz = 0;
  CalcularOrbita(objetos, 1000, 0, 0, &dx, &dy, &dz);
  CriarPlaneta(objetos, 1000, 0, 0, dx, dy, dz, 100, 100);*/
}

void EspecificarVisualizacao(){
  //especifica sistema de coordenadas de projeção
  glMatrixMode(GL_PROJECTION);
  //inicializa sistema de coordenadas de projeção
  glLoadIdentity();
  //especifica a projeção perspectiva
  gluPerspective(angle, fAspect, near, far);
  //especifica sistema de coordenadas do modelo
  glMatrixMode(GL_MODELVIEW);
  //inicializa sistema de coordenadas do modelo
  glLoadIdentity();
  //especifica posição do observador e do alvo
  gluLookAt(xcamera, ycamera, zcamera,  // posição da câmera
            xalvo, yalvo, zalvo,          // posição do alvo
            0, 1, 0);         // vetor UP da câmera
}

void ControlarTempo(int value){
  Colisao(objetos); //calcular colisoes
  Movimentar(dt, objetos); //atualizar posicao e velocidade dos objetos
  
  //seguir target
  int i;
  if(target > -1){
    i = target % objetos.size();
    xalvo = objetos[i]->getPosX();
    yalvo = objetos[i]->getPosY();
    zalvo = objetos[i]->getPosZ();
    
    GLfloat t = (GLfloat)M_PI*(teta/180.0);
    GLfloat p = (GLfloat)M_PI*(phi/180.0);
  
    xcamera = R*sin(t)*cos(p)+xalvo;
    ycamera = R*sin(p)+yalvo;
    zcamera = R*cos(t)*cos(p)+zalvo;
    
    EspecificarVisualizacao();
  }
  
  glutPostRedisplay();  //redesenhar tela
  
  glutTimerFunc(tempo, ControlarTempo, 1); //chamar funcao de tempo
}

void AlterarTamanhoJanela(GLint largura, GLint altura){
  // Para previnir uma divisão por zero
  if (altura == 0) altura = 1;

  // Especifica o tamanho da viewport
  glViewport(0, 0, largura, altura);

  // Calcula a correção de aspecto
  fAspect = (GLfloat)largura / (GLfloat)altura;
  
  EspecificarVisualizacao();
}

void GerenciarTeclado(unsigned char key, int x, int y){
  //mudanca de parametros da camera fixa
  if(freecam == false){
    switch(key){
      case ' ':
        teta = 45;
        phi = 36.5;
        target = -1;
        xalvo = yalvo = zalvo = 0;
        break;
      case 'w':
        if(phi < 85) phi += 5;
        break;
      case 's':
        if(phi > -85) phi -= 5;
        break;
      case 'a':
        teta -= 5;
        break;
      case 'd':
        teta += 5;
        break;
      case 'g': //ativa/desativar grid
        if(grid == true) grid = false;
        else if(grid == false) grid = true;
        break;
      case 'o': //colocar objeto em orbitar
        if(orbitar == true) orbitar = false;
        else if(orbitar == false) orbitar = true;
        break;
      case '1': //poeira
        tipo = 1;
        break;
      case '2': //planeta
        tipo = 2;
        break;
      case '3': //estrela
        tipo = 3;
        break;
      case 'r': //seguir objeto
        if(objetos.size() > 0) ++target;
        break;
      case 'c': //limpar cena
        apagarObjetos();
        break;
      case 'f': //ativar camera livre
        freecam = true;
        target = -1;
        break;
    }
    GLfloat t = (GLfloat)M_PI*(teta/180.0);
    GLfloat p = (GLfloat)M_PI*(phi/180.0);
  
    xcamera = R*sin(t)*cos(p)+xalvo;
    ycamera = R*sin(p)+yalvo;
    zcamera = R*cos(t)*cos(p)+zalvo;
  //camera livre
  }else{
    double t = 0.5;
    
    //andar pra frente e pra tras
    double dx = xalvo - xcamera, dy = yalvo - ycamera, dz = zalvo - zcamera;
    
    //andar de lado
    double lx = dz, lz = -dx;

    switch(key){
      case 'w':
        xcamera += t*dx;
        ycamera += t*dy;
        zcamera += t*dz;
        xalvo += t*dx;
        yalvo += t*dy;
        zalvo += t*dz;
        break;
      case 's':
        xcamera -= t*dx;
        ycamera -= t*dy;
        zcamera -= t*dz;
        xalvo -= t*dx;
        yalvo -= t*dy;
        zalvo -= t*dz;
        break;
      case 'a':
        xcamera += t*lx;
        zcamera += t*lz;
        xalvo += t*lx;
        zalvo += t*lz;
        break;
      case 'd':
        xcamera -= t*lx;
        zcamera -= t*lz;
        xalvo -= t*lx;
        zalvo -= t*lz;
        break;
      case 'g': //ativa/desativa grid
        if(grid == true) grid = false;
        else if(grid == false) grid = true;
        break;
      case 'f': //desativar camera livre
        freecam = false;
        teta = 45;
        phi = 36.5;
        R = 800;
        xalvo = yalvo = zalvo = 0;
        
        GLfloat t = (GLfloat)M_PI*(teta/180.0);
        GLfloat p = (GLfloat)M_PI*(phi/180.0);
      
        xcamera = R*sin(t)*cos(p)+xalvo;
        ycamera = R*sin(p)+yalvo;
        zcamera = R*cos(t)*cos(p)+zalvo;
        break;
    }
  }
  EspecificarVisualizacao();
}

void TeclasEspeciais(int key, int x, int y){
  if(freecam == false){
      if (key == GLUT_KEY_RIGHT) {
        if(dt < (double)tempo/100) dt += (double)tempo/10000;   
      }
      if (key == GLUT_KEY_LEFT) {
        if(dt > 0) dt -= (double)tempo/10000;   
      }
  }else{
      if (key == GLUT_KEY_UP){
        if(phi < 85) phi += 5;
      }else if(key == GLUT_KEY_DOWN){
        if(phi > -85) phi -= 5;
      }else if (key == GLUT_KEY_RIGHT) {
         teta -= 5;
      }else if (key == GLUT_KEY_LEFT) {
         teta += 5;
      }
      GLfloat t = (GLfloat)M_PI*(teta/180.0);
      GLfloat p = (GLfloat)M_PI*(phi/180.0);
  
      xalvo = R*sin(t)*cos(p)+xcamera;
      yalvo = R*sin(p)+ycamera;
      zalvo = R*cos(t)*cos(p)+zcamera;
  }
  EspecificarVisualizacao();
  glutPostRedisplay();
}

void GerenciarMouse(int button, int state, int x, int y){ 
  if(freecam == false){
      //criar novo objeto
      if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN){
        //converter coordenadas da janela (x,y) para coordenadas do mundo
        //obtém o z do alvo (profundidade desejada)
        double winX = (double)x;
        //janela do GLUT tem origem no canto superior esquerdo para o mouse, mas OpenGL espera origem em inferior
        double winY = (double)altura - (double)y;
        //usar a profundidade do alvo (zalvo) projetando o ponto do alvo para obter um valor de depth de janela
        //em vez de projetar, assumimos que queremos o ponto no plano com a mesma Z do alvo no espaço do mundo
        //assim, faremos um unproject com um depth aproximado usando a posição da câmera-alvo
        GLdouble model[16];
        GLdouble proj[16];
        GLint viewport[4];
        glGetDoublev(GL_MODELVIEW_MATRIX, model);
        glGetDoublev(GL_PROJECTION_MATRIX, proj);
        glGetIntegerv(GL_VIEWPORT, viewport);

  //projetar a posição do alvo para coordenadas de janela para obter um winZ apropriado
  GLdouble winXm, winYm, winZ;
  GLdouble objX, objY, objZ;
        gluProject((GLdouble)xalvo, (GLdouble)yalvo, (GLdouble)zalvo, model, proj, viewport, &winXm, &winYm, &winZ);
        //agora desfazer a projeção usando o winZ no mouse (mantendo o mesmo depth do alvo)
        if(!gluUnProject((GLdouble)x, (GLdouble)altura - (GLdouble)y, winZ, model, proj, viewport, &objX, &objY, &objZ)){
          //falha no unproject — como fallback usar coordenadas convertidas simples em plano Y=yalvo
          objX = (GLdouble)(x - largura/2);
          objY = (GLdouble)yalvo;
          objZ = (GLdouble)(y - altura/2);
        }
        //criar objeto
        CriarObjeto(objX, objY, objZ);
      }else if(button == 3 && state != GLUT_UP && freecam == false){
        //dar zoom (rolar pra cima)
        if(R > 200) R -= R/4;
      }else if(button == 4 && state != GLUT_UP && freecam == false){
        //tirar zoom (rolar pra baixo)
        R += R/4;
      }
      GLfloat t = (GLfloat)M_PI*(teta/180.0);
      GLfloat p = (GLfloat)M_PI*(phi/180.0);
      
      xcamera = R*sin(t)*cos(p)+xalvo;
      ycamera = R*sin(p)+yalvo;
      zcamera = R*cos(t)*cos(p)+zalvo;
  }
  EspecificarVisualizacao();
  glutPostRedisplay();
}

int main(int argc, char **argv){
  //inicializacao variaveis janela
  largura = 1240;
  altura = 720;
  fAspect = (GLfloat)largura/(GLfloat)altura;
  
  //inicializacao variaveis camera
  xalvo = yalvo = zalvo = 0;
  target = -1;
  teta = 45;
  phi = 36.5;
  R = 1000;
  near = 0.1;
  far = 1000000;
  angle = 45;
  freecam = false;
  
  GLfloat t = (GLfloat)M_PI*(teta/180.0);
  GLfloat p = (GLfloat)M_PI*(phi/180.0);
  
  xcamera = R*sin(t)*cos(p)+xalvo;
  ycamera = R*sin(p)+yalvo;
  zcamera = R*cos(t)*cos(p)+zalvo;
  
  //objetos
  tipo = 1;
  orbitar = false;
  
  //grid
  grid = true;
  
  //cena de fundi
  GerarEstrelinhas();
  
  //geracao de numeros aleatorios
  struct timeval tv;
  gettimeofday(&tv, NULL);
  unsigned int seed = tv.tv_sec ^ tv.tv_usec;
  srand(seed);
  
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  
  glutInitWindowPosition(500,100);
  glutInitWindowSize(largura, altura);
  glutCreateWindow("Simulacao");
  
  glutTimerFunc(17, ControlarTempo, 1);
  
  EspecificarVisualizacao();
  
  glutDisplayFunc(DesenharCena);
  glutReshapeFunc(AlterarTamanhoJanela);
  glutKeyboardFunc(GerenciarTeclado);
  glutMouseFunc(GerenciarMouse);
  glutSpecialFunc(TeclasEspeciais);
  Inicializar();
  glutMainLoop();
  
  return 0;
}
