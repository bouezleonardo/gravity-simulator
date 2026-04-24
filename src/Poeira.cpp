#include <GL/glut.h>
#include <math.h>
#include "Poeira.h"

Poeira::Poeira() : Objeto(){
  forma = 0;
}

Poeira::Poeira(double x, double y, double z, double dx, double dy, double dz, double m, double r, int f) : Objeto(x, y, z, dx, dy, dz, m, r){
  forma = f;
}

void Poeira::Desenhar(){
  //SUPERFICIE
  glColor3f(cor[0], cor[1], cor[2]);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo, 0, 0, 1); //rotacao no eixo
    glScaled(raio/sqrt(3), raio/sqrt(3), raio/sqrt(3));
    if(forma == 0) glutSolidDodecahedron();
    if(forma == 1) glutSolidIcosahedron();
  glPopMatrix();
  
  //GRID
  glColor3f(cor[0]-0.2f, cor[1]-0.2f, cor[2]-0.2f);
  glPushMatrix();
    glTranslated(pos[0], pos[1], pos[2]); //levar para posicao
    glRotated(obliqx, 1, 0, 0); //obliquidade x
    glRotated(obliqy, 0, 1, 0); //obliquidade y
    glRotated(angulo, 0, 0, 1); //rotacao no eixo
    glScaled(1.025*raio/sqrt(3), 1.025*raio/sqrt(3), 1.025*raio/sqrt(3));
    if(forma == 0) glutWireDodecahedron();
    if(forma == 1) glutWireIcosahedron();
  glPopMatrix();
}
