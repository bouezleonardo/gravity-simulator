#pragma once
#include "Objeto.h"

class Estrela : public Objeto{
private:
  double luz;

public:
  //construtor default
  Estrela();
  
  //construtor
  Estrela(double x, double y, double z, double dx, double dy, double dz, double m, double r, double l);
  
  //funcao para chamar no desenhar
  void Desenhar() override;
};
