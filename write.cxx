#include "TFile.h"
#include "TTree.h"
#include "TRandom3.h"
#include "TROOT.h"
#include "Particle.h"

void write() {
  // Initialize your object e.g. as a pointer
  Particle *p = new Particle();

  // Create your root file here
  TFile *f = TFile::Open("tree_file.root", "RECREATE");

  // Create your TTree here
  TTree *tree = new TTree("tree", "Tree with Particle objects");
  tree->SetDirectory(f); // file owns the tree - prevents double delete

  // And the associated branches underneath
  tree->Branch("particle", "Particle", &p);



  // Now we create our loop for filling the tree with some random data
  
  Int_t nEvents = 10000;
  if (!gRandom) gRandom = new TRandom3(0);  
  for (Int_t i{0}; i < nEvents; i++) { // define how many events you want
    // Initialize your new object below
    p->px = gRandom->Gaus(0, 0.02);
    p->py = gRandom->Gaus(0, 0.02);
    p->pz = gRandom->Gaus(0, 0.02);

    // Now fill tree
    tree->Fill();
  }

  // Remember to delete it again otherwise you will have memory leak!
  delete p;

  // save the tree/file
  f->Write();
  delete f; 
}
