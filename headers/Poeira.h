#pragma once
#include "Objeto.h"

class Poeira : public Objeto{
private:
  int forma; 
  
public:
  //construtor default
  Poeira();
  
  //construtor
  Poeira(double x, double y, double z, double dx, double dy, double dz, double m, double r, int f);
  
  //funcao para chamar no desenhar
  void Desenhar() override;
};
