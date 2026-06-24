void run(std::string filename1, std::string DialNames, TCanvas *canv) 
{

  //root 'drawSplines.cxx("../../../files/MasterAnaDev_mc_AnaTuple_run00113270_Playlist_gudi.root")'

  // Open the file and get the tree
    TFile *file = new TFile(filename1.c_str());
    TTree *tree = (TTree*)file->Get("MasterAnaDev");

    // Use the TClonesArray for each branch
    TClonesArray *SPLINE_1 = new TClonesArray();
    tree->SetBranchAddress(DialNames.c_str(), &SPLINE_1);

    int nentries = tree->GetEntries();
    std::cout << "Processing " << nentries << " entries for branch: " << DialNames << std::endl;

    // Reuse the graph and spline objects
    //TGraph *graphSpline;
    //TSpline3 *Tspline = nullptr;

    int myev = 12;
    for (int i = myev; i < myev+5; ++i)  // Process 1 event only
    {

            // Reuse the graph and spline objects
        TGraph *graphSpline;
        TSpline3 *Tspline = nullptr;

        tree->GetEntry(i);
        //cout<<SPLINE_1->GetEntries()<<endl;
        graphSpline = (TGraph*)((SPLINE_1)->At(0));

        // Skip if the graph is empty or has only one knot
        if (!graphSpline || graphSpline->GetN() <= 1) {
            std::cerr << "Skipping event " << i << ": graph has only one knot or is null." << std::endl;
            continue;
        }

        // Set canvas pad and grid
        canv->cd();
        gPad->SetGrid();
        gPad->SetLeftMargin(0.2);  // Set margin to fit the Y-axis label

        // Configure graph appearance
        graphSpline->SetLineStyle(kSolid);
        graphSpline->SetLineColor(kBlue);
        graphSpline->SetMarkerStyle(5);
        graphSpline->SetMarkerColor(kRed);
        graphSpline->SetTitle(Form("%s - Event %i", DialNames.c_str(), i));
        graphSpline->GetYaxis()->SetTitle("weight");
        graphSpline->GetXaxis()->SetTitle("parameter variation");

        // Create and configure the spline
        if (Tspline) delete Tspline;  // Avoid memory leaks by deleting the old spline
        Tspline = new TSpline3(Form("%s - Event %i", DialNames.c_str(), i), graphSpline);
        Tspline->SetLineColor(kRed);

        // Draw the graph and spline
        graphSpline->Draw("ALP");
        Tspline->Draw("SAME");

        // No need for frequent canvas updates; only update if necessary
        canv->Update();
    canv->Print("dialsMINERvA.pdf");

    }


    // Cleanup
    delete SPLINE_1;
    delete file;
}

void drawSplines(std::string filename1) 
{
    // List of branch prefixes
    std::vector<std::string> branchPrefixes = {
      "truth_genie_wgt_MaCCQE",
      "truth_genie_wgt_MaRES",
      "truth_genie_wgt_MvRES"
            };

    // Create a canvas and open the PDF file once
    TCanvas *canv = new TCanvas("canv", "canv", 341, 424);
    canv->Print("DialsDUNE.pdf[");  // Open the PDF file

    // Loop over the branch prefixes and run the function
    for (const auto& prefix : branchPrefixes) {
        run(filename1, prefix + "_TGraph", canv);
    }

    // Close the PDF file
    canv->Print("DialsDUNE.pdf]");
    delete canv;  // Clean up canvas
}
