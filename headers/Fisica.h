#pragma once
#include <vector>
#include "Planeta.h"
#include "Poeira.h"

void CriarPlaneta(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double raio);

void CriarPoeira(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double size, int forma);

void CriarEstrela(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double raio, double luz);

void Movimentar(double dt, std::vector<Objeto *> objetos);

void Colisao(std::vector<Objeto *> &objetos);

void CalcularOrbita(std::vector<Objeto *> objetos, double x, double y, double z, double *dx, double *dy, double *dz);
