#ifndef __PARTICLE_H__
#define __PARTICLE_H__

#include "TObject.h"

class Particle : public TObject {
public:
  Particle(); // default constructor
  Particle(Int_t variable); // some other constructor
  virtual ~Particle(); // destructor

  Double_t px;
  Double_t py;
  Double_t pz;

  Double_t P() const;

private:
  // some private members 
  Int_t fVar;

  ClassDef(Particle, 1) // your_class
};

#endif
