#include "TFile.h"
#include "TTree.h"
#include "TH2D.h"
#include "TCanvas.h"
#include "Particle.h"

void read() {
    // initialize your object
    Particle *p = 0;
    
    // open your file
    TFile *f = TFile::Open("tree_file.root");
    
    // get your tree
    TTree *tree = (TTree*)f->Get("tree");
    
    // remember to set the branch address
    tree->SetBranchAddress("particle", &p);
    
    // 8. Fill a TH2 with px and py
    TH2D *h2 = new TH2D("h2", "px vs py;px;py", 100, -0.1, 0.1, 100, -0.1, 0.1);
    
    // Get number of entries
    Int_t N = tree->GetEntries();
    
    // Loop over the whole tree
    for (Int_t i = 0; i < N; i++) {
        tree->GetEntry(i);
        h2->Fill(p->px, p->py);
    }
    
    // Draw the TH2
    TCanvas *c1 = new TCanvas("c1", "Canvas 1", 800, 600);
    h2->Draw("colz");
    c1->SaveAs("px_vs_py.png");
    
    // 9. Use TTree::Draw for scatter plot
    TCanvas *c2 = new TCanvas("c2", "Canvas 2", 800, 600);
    tree->Draw("px*py:pz", "sqrt(px*px + py*py + pz*pz) < 0.05", "colz");
    c2->SaveAs("pxpy_vs_pz.png");
    
    // Cleanup
    delete h2;
    delete c1;
    delete c2;
    delete tree;
    delete f;
}
