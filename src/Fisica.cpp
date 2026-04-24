#include <vector>
#include <bits/stdc++.h>
#include <math.h>
#include "Planeta.h"
#include "Poeira.h"
#include "Estrela.h"

const double G = 6.67;

void CriarPlaneta(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double raio){
  float r, g, b;
  double ox, oy, rot;
  
  r = (float)(rand() % 5 + 3)/10;
  g = (float)(rand() % 5 + 3)/10;
  b = (float)(rand() % 5 + 3)/10;
  
  //rotacao
  rot = rand() % 4; //velocidade de rotacao
  
  ox = rand() % 361; //obliquidade x
  oy = rand() % 361; //obliquidade y
  
  Planeta *p = new Planeta(x, y, z, dx, dy, dz, massa, raio);
  p->setCor(r, g, b);
  p->setObliqX(ox);
  p->setObliqY(oy);
  p->setVelRot(rot);
  
  objetos.push_back(p);
}

void CriarPoeira(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double size, int forma){
  float r, g, b;
  double ox, oy, rot;
  
  //tons de marrom
  r = (float)(rand() % 40 + 120) / 255.0f;  // 120-160
  g = (float)(rand() % 40 + 80) / 255.0f;   // 80-120
  b = (float)(rand() % 30 + 50) / 255.0f;   // 50-80
  
  //rotacao
  rot = rand() % 4; //velocidade de rotacao
  
  ox = rand() % 361; //obliquidade x
  oy = rand() % 361; //obliquidade y
  
  Poeira *p = new Poeira(x, y, z, dx, dy, dz, massa, size, forma);
  p->setCor(r, g, b);
  p->setObliqX(ox);
  p->setObliqY(oy);
  p->setVelRot(rot);
  
  objetos.push_back(p);
}

void CriarEstrela(std::vector<Objeto *> &objetos, int x, int y, int z, double dx, double dy, double dz, double massa, double raio, double luz){
  float r, g, b;
  double ox, oy, rot;
  
  //tons de amarelo
  r = 0.8f + (rand() % 21) / 100.0f;  // 0.8–1.0
  g = 0.8f + (rand() % 21) / 100.0f;  // 0.8–1.0
  b = 0.2f + (rand() % 20) / 100.0f;         // 0.0–0.2

  //rotacao
  rot = rand() % 4+1; //velocidade de rotacao
  
  ox = rand() % 361; //obliquidade x
  oy = rand() % 361; //obliquidade y
  
  Estrela *p = new Estrela(x, y, z, dx, dy, dz, massa, raio, luz);
  p->setCor(r, g, b);
  p->setObliqX(ox);
  p->setObliqY(oy);
  p->setVelRot(rot);
  
  objetos.push_back(p);
}

//calcula colisao
void Colisao(std::vector<Objeto *> &objetos){
  double tam, x, y, z; //var auxiliares
  double mp[3], mq[3]; //momentos lineares dos objetos p e q
  Objeto *p, *q, *t;
  int rem; //indice elemento removido
  
  //objetos
  for(int i = 0;i < objetos.size();++i){
    //calcular campo para cada planeta
    p = objetos[i];
    
    for(int j = i+1;j < objetos.size();++j){
      q = objetos[j];
      //vetor de um planeta a outro
      x = q->getPosX() - p->getPosX();
      y = q->getPosY() - p->getPosY();
      z = q->getPosZ() - p->getPosZ();
      
      //tamanho do vetor para normalizar e saber a distancia
      tam = sqrt(x*x+y*y+z*z);
      
      //verificar colisao
      if(tam > p->getRaio()+q->getRaio()) continue;
      
      //calcular momento de p
      mp[0] = p->getVelX()*p->getMassa();
      mp[1] = p->getVelY()*p->getMassa();
      mp[2] = p->getVelZ()*p->getMassa();
      
      //calcular momento de q
      mq[0] = q->getVelX()*q->getMassa();
      mq[1] = q->getVelY()*q->getMassa();
      mq[2] = q->getVelZ()*q->getMassa();
      
      //momento de t (resultado da colisao)
      double mt[3] = {mp[0]+mq[0], mp[1]+mq[1], mp[2]+mq[2]};
      
      //verificar qual o maior planeta
      if(p->getRaio() >= q->getRaio()){
        t = p;
        rem = j; //q (indice j) sera absorvido
      }else{
        t = q;
        rem = i; //p (indice i) sera absorvido
      }
      
      //novo objeto resultante da colisao
      t->setMassa(p->getMassa()+q->getMassa()); //aumenta a massa do maior
      t->setRaio(t->getRaio()+(p->getRaio()+q->getRaio())/100); //aumenta o raio do maior
      //velocidade de t
      t->setVelX(mt[0]/t->getMassa());
      t->setVelY(mt[1]/t->getMassa());
      t->setVelZ(mt[2]/t->getMassa());
      
      //remover objeto absorvido na colisao
      delete objetos[rem];
      objetos.erase(remove(objetos.begin(), objetos.end(), objetos[rem]), objetos.end());
      
      //reajustar indices
      if(rem != objetos.size()-1){
        if(rem == j){
          --j; //evitar que pule um objeto
          if(i > j) --i; //se o j estiver atras de i
        }else{
          --i; //evitar que pule um objeto
          break;
        }
      }
    }
  }
}

//calcula a forca gravitacional e movimenta os ojetos
void Movimentar(double dt, std::vector<Objeto *> objetos){
  double campo[3]; //campo gravitacional para cada planeta (aceleracao)
  double massa, tam, x, y, z; //var auxiliares
  Objeto *p, *q;
  
  //objetos
  for(int i = 0;i < objetos.size();++i){
    campo[0] = campo[1] = campo[2] = 0;
  
    //calcular campo para cada planeta
    p = objetos[i];
    for(int j = 0;j < objetos.size();++j){
      if(i == j) continue; //evitar calcular em si mesmo
      q = objetos[j];
      //vetor de um planeta a outro
      x = q->getPosX() - p->getPosX();
      y = q->getPosY() - p->getPosY();
      z = q->getPosZ() - p->getPosZ();
      
      //tamanho do vetor para normalizar e saber a distancia
      tam = sqrt(x*x+y*y+z*z);
      
      if(tam <= 0) continue; //evitar divisoes por zero
      
      massa = q->getMassa();
      
      //montar campo
      campo[0] += (massa*G/(tam*tam))*x/tam;
      campo[1] += (massa*G/(tam*tam))*y/tam;
      campo[2] += (massa*G/(tam*tam))*z/tam;
    }
    //movimentar objeto
    p->MovimentarObjeto(campo, dt);
  }
}

//calcula a velocidade para orbita com relacao ao objeto mais massivo
void CalcularOrbita(std::vector<Objeto *> objetos, double x, double y, double z, double *dx, double *dy, double *dz){
  Objeto *p, *q;
  double massa, tam, norm, xc, yc, zc, xv, yv, zv; //tamanho do vetor (distancia) e entradas do vetor velocidade
  
  //pegar o primeiro objeto
  p = objetos[0];
  
  //procurar o objeto mais massivo
  for(int i = 1;i < objetos.size();++i){
    q = objetos[i];
    if(p->getMassa() < q->getMassa()){
      p = q;
    }
  }
  //vetor que liga centro do objeto ao objeto massivo
  xc = p->getPosX() - x;
  yc = p->getPosY() - y;
  zc = p->getPosZ() - z;
  
  tam = sqrt(xc*xc+yc*yc+zc*zc); //distancia (tamanho do vetor) que liga os objetos
  
 //escolher um vetor qualquer não paralelo para construir tangencial
  double ax = 0, ay = 1, az = 0; //eixo y arbitrário
  if(xc == 0 && zc == 0){ax = 0; ay = 0; az = 1;} //quando for paralelo ao eixo y
  
  //produto vetorial
  xv = yc*az - zc*ay;
  yv = zc*ax - xc*az;
  zv = xc*ay - yc*ax;
  
  norm = sqrt(xv*xv+yv*yv+zv*zv);
   
  massa = p->getMassa();
  
  if(tam > 0){
    *dx = sqrt(G*massa/tam)*xv/norm + p->getVelX();
    *dy = sqrt(G*massa/tam)*yv/norm + p->getVelY();
    *dz = sqrt(G*massa/tam)*zv/norm + p->getVelZ();
  }else{
    *dx = 0;
    *dy = 0;
    *dz = 0;
  }
}
