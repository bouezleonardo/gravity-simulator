#include <GL/glut.h>
#include "Planeta.h"

Planeta::Planeta() : Objeto(){}

Planeta::Planeta(double x, double y, double z, double dx, double dy, double dz, double m, double r) : Objeto(x, y, z, dx, dy, dz, m, r){}

void Planeta::Desenhar(){
  //SUPERFICIE
  glColor3f(cor[0], cor[1], cor[2]);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo, 0, 0, 1); //rotacao no eixo
    glutSolidSphere((GLdouble)raio, 100, 100);
  glPopMatrix();
  
  //GRID
  glColor3f(cor[0]-0.2f, cor[1]-0.2f, cor[2]-0.2f);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo, 0, 0, 1); //rotacao no eixo
    glScaled(1.025, 1.025, 1.02);
    glutWireSphere((GLdouble)raio, 15, 15);
  glPopMatrix();
  
  //ATMOSFERA
  glEnable(GL_BLEND); //ativar opacidade
  glColor4f(cor[0]+0.2f, cor[1]+0.2f, cor[2]+0.2f, 0.5);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]);
    glScaled(1.1, 1.1, 1.1);
    glutSolidSphere((GLdouble)raio, 100, 100);
  glPopMatrix();
  glDisable(GL_BLEND); //desativar transparencia
}
