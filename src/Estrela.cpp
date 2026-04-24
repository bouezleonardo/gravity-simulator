#include <GL/glut.h>
#include "Estrela.h"

Estrela::Estrela() : Objeto(){
  luz = 0;
}

Estrela::Estrela(double x, double y, double z, double dx, double dy, double dz, double m, double r, double l) : Objeto(x, y, z, dx, dy, dz, m, r){
  luz = l;
}

void Estrela::Desenhar(){
  // Define os parâmetros da luz de número 0
  GLfloat posicaoLuz[4]={(GLfloat)pos[0], (GLfloat)pos[1], (GLfloat)pos[2], 1.0};
  GLfloat luzDifusa[4]={0.5, 0.5, 0.5, 1.0};
  GLfloat luzEspecular[4]={1.0, 1.0, 1.0, 1.0};
  glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);
  glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);
  glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);
  glEnable(GL_LIGHT0);
  
  //SUPERFICIE
  GLfloat e1[4]={(GLfloat)(cor[0]*luz), (GLfloat)(cor[1]*luz), (GLfloat)(cor[2]*luz), 1.0}; 
  glMaterialfv(GL_FRONT, GL_EMISSION, e1);
  
  glColor3f(cor[0], cor[1], cor[2]);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo, 0, 0, 1); //rotacao no eixo
    glutSolidSphere((GLdouble)raio, 100, 100);
  glPopMatrix();
  
  glEnable(GL_BLEND); //ativar transparencia
  glColor4f(cor[0], cor[1], cor[2], 0.5);
  
  //emissao atmosfera
  GLfloat e2[4]={e1[0]*0.9f, e1[1]*0.9f, e1[2]*0.9f, 1.0}; 
  glMaterialfv(GL_FRONT, GL_EMISSION, e2);
  
  //VENTOS
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo*2, 0, 0, 1); //rotacao no eixo
    glScaled(raio*1.2, raio*1.2, raio*1.2);
    glutSolidIcosahedron();
  glPopMatrix();
  
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(-angulo*2, 1, 0, 0); //rotacao no eixo
    glScaled(raio*1.2, raio*1.2, raio*1.2);
    glutSolidIcosahedron();
  glPopMatrix();
  
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(-angulo*2, 0, 1, 0); //rotacao no eixo
    glScaled(raio*1.2, raio*1.2, raio*1.2);
    glutSolidIcosahedron();
  glPopMatrix();
  
  glDisable(GL_BLEND); //desativar transparencia
  
  //retira emissao
  GLfloat sem_emissao[4]={0, 0, 0, 1.0}; 
  glMaterialfv(GL_FRONT, GL_EMISSION, sem_emissao);
}
