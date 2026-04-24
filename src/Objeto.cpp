#include <GL/glut.h>
#include "Objeto.h"

Objeto::Objeto(){
  pos[0] = pos[1] = pos[2] = 0;
  vel[0] = vel[1] = vel[2] = 0;
  raio = massa = 1;
  obliqx = obliqy = rot = angulo = 0;
  cor[0] = cor[1] = cor[2] = 1;
  
  count = 0;
  j = 0;
}

Objeto::Objeto(double x, double y, double z, double dx, double dy, double dz, double m, double r){
  //posicao inicial
  pos[0] = x;
  pos[1] = y;
  pos[2] = z;
  
  //velocidade inicial
  vel[0] = dx;
  vel[1] = dy;
  vel[2] = dz;
  
  massa = m; //raio
   raio = r;
  
  obliqx = obliqy = rot = angulo = 0;
  cor[0] = cor[1] = cor[2] = 0.8;
  
  count = 0;
  j = 0;
}

Objeto::~Objeto(){}

void Objeto::Desenhar(){}

void Objeto::MovimentarObjeto(double campo[3], double dt){
  for(int i = 0;i < 3;++i){
    //atualizar velocidade
    //v = v0 + a*t
    vel[i] += campo[i]*dt;
    
    //atualizar posicao
    //posicao S = S0 + V0*t
    pos[i] += vel[i]*dt;
  }
  if(angulo >= 360) angulo = 0;
  angulo += rot*dt*10;
  
  if(count < 500) count++;
  ++j;
  
  rastro[j%500][0] = pos[0];
  rastro[j%500][1] = pos[1];
  rastro[j%500][2] = pos[2];
}

void Objeto::DesenharRastro(){
  glColor3f(1.0f, 1.0f, 1.0f);
  glBegin(GL_POINTS);
  for(int i = 0;i < count;++i){
    glVertex3d(rastro[i][0], rastro[i][1], rastro[i][2]);
  }
  glEnd();
}

//metodos set
void Objeto::setCor(float r, float g, float b){
  cor[0] = r;
  cor[1] = g;
  cor[2] = b;
}
void Objeto::setMassa(double m){
  massa = m;
}
void Objeto::setRaio(double r){
  raio = r;
}
void Objeto::setVelX(double vx){
  vel[0] = vx;
}
void Objeto::setVelY(double vy){
  vel[1] = vy;
}
void Objeto::setVelZ(double vz){
  vel[2] = vz;
}
void Objeto::setObliqX(double ox){
  obliqx = ox;
}
void Objeto::setObliqY(double oy){
  obliqy = oy;
}
void Objeto::setVelRot(double r){
  rot = r;
}

//metodos get
double Objeto::getMassa(){return massa;}

double Objeto::getPosX(){return pos[0];}
double Objeto::getPosY(){return pos[1];}
double Objeto::getPosZ(){return pos[2];}

double Objeto::getRaio(){return raio;}

double Objeto::getVelX(){return vel[0];}
double Objeto::getVelY(){return vel[1];}
double Objeto::getVelZ(){return vel[2];}
