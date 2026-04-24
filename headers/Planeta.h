#pragma once
#include "Objeto.h"

class Planeta : public Objeto{
public:
  //construtor default
  Planeta();
  
  //construtor
  Planeta(double x, double y, double z, double dx, double dy, double dz, double m, double r);
  
  //funcao para chamar no desenhar
  void Desenhar() override;
};
