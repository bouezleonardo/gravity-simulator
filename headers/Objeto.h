#pragma once
#include <vector>

class Objeto{
protected:
  double raio, massa, obliqx, obliqy, angulo, rot; 
  double pos[3], vel[3], rastro[500][3];
  float cor[3];

private:
  int count, j; //vetor circular

public:
  //construtor default
  Objeto();
  
  //construtor
  Objeto(double x, double y, double z, double dx, double dy, double dz, double m, double r);
  
  //destrutor
  virtual ~Objeto();
  
  //funcao para chamar no controle de tempo
  virtual void MovimentarObjeto(double campo[3], double dt);
  
  //funcao para chamar no desenhar
  virtual void Desenhar();
  void DesenharRastro();
  
  //metodos set
  void setCor(float r, float g, float b);
  void setMassa(double m);
  void setRaio(double r);
  
  void setVelX(double vx);
  void setVelY(double vy);
  void setVelZ(double vz);
  
  void setObliqX(double ox);
  void setObliqY(double oy);
  void setVelRot(double rot);
  
  //metodos get
  double getMassa();
  
  double getPosX();
  double getPosY();
  double getPosZ();
  
  double getRaio();
  
  double getVelX();
  double getVelY();
  double getVelZ();
  
};
