#include <iostream>
#include <string>
#include <TSystem.h>
#include <TClonesArray.h>
#include <TChain.h>
#include <TTree.h>
#include <TFile.h>
#include <TGraph.h>
#include <vector>
#include <map>

// This was taken from
// https://github.com/GUNDAM-DUNE-Inputs/gudi-lbl-tdr25a/tree/main/macros/fileConvertor
// See the Readme here https://github.com/GUNDAM-DUNE-Inputs/gudi-lbl-tdr25a/blob/main/macros/fileConvertor/README.md
//
//g++ -o prepareGundamMCTree_MaCh3Input prepareGundamMCTree_MaCh3Input.cpp -I$(root-config --incdir) $(root-config --libs) -std=c++17
//prepareGundamMCTree_MaCh3Input "$selected_file"


#include "TSystem.h"

using namespace TMath;

const double DELMSQ_31 = 2.515e-3; // In eV^2
const double LOSC = 1300.; // In km

const double THETA_23 = 0.859;
const double THETA_13 = 0.150;

// GUNDAM_FIT_INPUTS
// Can abstract the directory path.

//This is never used?
std::vector<TString> FHCnonswap_MaCh3 = {
  "/datalocal/minerva/MinervaTuplesP8/mc/tinymc_me1N/MasterAnaDev_mc_AnaTuple_run00113270_Playlist.root",
  //"/datalocal/minerva/MinervaTuplesP8/mc/tinymc_me1N/MasterAnaDev_mc_AnaTuple_run00113271_Playlist.root"
};


double POTperYear = 1.1e21;
double FHCnonswapPOT = 1.62824e24;
double FHCnueswapPOT = 1.62063e24;
double FHCtauswapPOT = 5.18551e24;

double RHCnonswapPOT = 3.27608e24;
double RHCnueswapPOT = 3.24713e24;
double RHCtauswapPOT = 8.58955e24;

double scaleCorrection = 40. / 1.13; //1.13 is kt
// For the 7-year nominal exposure is 40/1.13 * 1.1e21 * 3.5 which is the same
// for FHC and RHC since we're splitting half/half
double POT_desired = scaleCorrection * POTperYear * (3.5);


void fillArrayWithWeights(int size, std::vector<double>& array, int centralIndex, double centralValue, double shiftStep) {
    for (int i = 0; i < size; i++) {
        double value = centralValue + (i - centralIndex) * shiftStep;
        array.push_back(value);
    }
}

void expandAndAdd(std::vector<TString>& output, const std::vector<TString>& input) {
    for (TString name : input) {
        gSystem->ExpandPathName(name);
        output.emplace_back(name);
    }
}

TString createOutputFileName(const TString& inputFile) {
    TString outputDir = gSystem->Getenv("GUNDAM_FILES");  // Expand env variable
    gSystem->Exec(Form("mkdir -p %s", outputDir.Data())); // Ensure the output directory exists

    TString baseFileName = gSystem->BaseName(inputFile);  // Extract file name
    TString outputFileName = outputDir + "/" + baseFileName;
    outputFileName.ReplaceAll(".root", "_gudi.root");

    return outputFileName;
}

void CopyMCTree(const std::string& inputFile) {

    // This enables file list behavior if I change the inputs.
    // I'm going to just let it contain the single inputFile.
    
    std::vector<TString> all_files;

    // The GUNDAM-DUNE folks did an override
    // Because they needed to manage nue, numu, etc.
    // I want the single file behavior.
    // With a vector of TStrings.
    // This expandAndAdd iterates over the two lines
    // And can be repeated for all their oscillation samples.
    //expandAndAdd(all_files, FHCnonswap_MaCh3);
    // these are the two lines because my case is so simple.
    // I could engineer this is called with a list instead.  Nah.
    // MINERvA MC files are so big already, never want that.

    gSystem->ExpandPathName(inputFile.c_str());
    all_files.emplace_back(inputFile);

    // I took out a file-not-found test so beware of lack of an error.
    // Print information for debugging purposes
    std::cout << "Processing " << " file " << inputFile << std::endl;

    TString filename = "";

    // Fill the chain to be copied.
    // Since MINERvA MC files are huge may never want a chain here.
    // But I'm lazy and won't engineer it back to a single file.
    // So its a TChain of just one file.
    // It doesn't need to be called caf, or MasterAnaDev either, right?
    std::unique_ptr<TChain> ch1 = std::make_unique<TChain>("MasterAnaDev");
    ch1->Add(inputFile.c_str());
    // MINERvA files are so huge we hit some limits.
    ch1->SetMaxVirtualSize(2E9);  // This doesn't work as expected.

    // This was already commented out and is in createOutputFileName()
    // Create the output file with a unique suffix
    //std::string baseName = gSystem->BaseName(inputFile.c_str());
    //std::string outputFileName = baseName.substr(0,baseName.find(".root"));
    //outputFileName = "${OA_OUTPUTS}" + outputFileName + "_gudi.root";

    TString outputFileName = createOutputFileName(inputFile);
    TFile* outputFile = new TFile(outputFileName, "RECREATE");

    // These are leftover from the DUNE case
    // But eventually we need the equivalent.
    int isCC = 1;
    double POTScaledOscweight = 0.0;
    double POT_generated = 0.0;
    int isNC = 0;
    int isRHC = 0;
    int mode = 0;
    int mc_intType = 0;
    int nuHelicity = 0;

    // Turn off all the branches to start
    ch1->SetBranchStatus("*", false);
    // Here I can remove a ton of branches with wildcards.
    // What if I build up my minimum set.

    // Turn on only the five I want for my limited test
    ch1->SetBranchStatus("truth_genie_wgt_MaRES",true);
    ch1->SetBranchStatus("truth_genie_wgt_MvRES",true);
    ch1->SetBranchStatus("truth_genie_wgt_MaCCQE",true);
    ch1->SetBranchStatus("MasterAnaDev_E",true);  // To test the histogram and fit
    ch1->SetBranchStatus("MasterAnaDev_minos_trk_eqp_qp");  // To test the cut

    
    // Some other branches if I expand these tests.
    ch1->SetBranchStatus("mc_Q2",true);
    ch1->SetBranchStatus("mc_run",true);
    ch1->SetBranchStatus("mc_subrun",true);
    ch1->SetBranchStatus("ev_run",true);
    ch1->SetBranchStatus("ev_subrun",true);
    ch1->SetBranchStatus("ev_gate",true);
    ch1->SetBranchStatus("MasterAnaDev_nuHelicity",true);
    ch1->SetBranchStatus("MasterAnaDev_nuFlavor",true);
    ch1->SetBranchStatus("MasterAnaDev_vtx",true);
    ch1->SetBranchStatus("ANN_vtx",true);
    ch1->SetBranchStatus("blob_recoil_E_od",true);
    ch1->SetBranchStatus("blob_recoil_E_nucl",true);
    //event_tree->SetBranchStatus("blob_recoil_E_hcal_1",true);
    //event_tree->SetBranchStatus("blob_recoil_E_hcal_2",true);
    //event_tree->SetBranchStatus("blob_recoil_E_hcal_3",true);
    //event_tree->SetBranchStatus("blob_recoil_E_hcal_4",true);
    ch1->SetBranchStatus("mc_incomingE",true);
    ch1->SetBranchStatus("mc_intType",true);
    ch1->SetBranchStatus("part_response_total_recoil_passive_allNonMuonClusters_id",true);
    ch1->SetBranchStatus("part_response_total_recoil_passive_allNonMuonClusters_od",true);
    ch1->SetBranchStatus("MasterAnaDev_leptonE");   // this is a four-vector
    ch1->SetBranchStatus("MasterAnaDev_in_fiducial_area");
    ch1->SetBranchStatus("MasterAnaDev_minos_trk_eqp_qp");

    // One of the new branches I'm adding.
    //ch1->SetBranchAddress("isCC", &isCC);

    // I am going to assign this to mode, change names later.
    ch1->SetBranchAddress("mc_intType", &mc_intType);
    ch1->SetBranchAddress("MasterAnaDev_nuHelicity", &nuHelicity);
   
    // Next make this just two
    
    std::vector<std::string> branchPrefixes = {
        "truth_genie_wgt_MaCCQE",
	"truth_genie_wgt_MaRES",
	"truth_genie_wgt_MvRES"
    };

    std::map<std::string, int> nshiftsMap;
    std::map<std::string, double> cvwgtMap;
    std::map<std::string, Double_t*> wgtMap;  // Pointer for array of weights
    std::map<std::string, std::vector<Double_t>> Xarray;
    std::map<std::string, double> priorMap;
    std::map<std::string, double> sigmaMap;
    double prior = 0;

    // This is a loop over branches that are 7 element arrays
    // its using the for (auto) syntax, but its iterating over a vector of strings.
    for (const auto& prefix : branchPrefixes) {

      // Minerva doesn't have cvwgt and the naming convention is different
      //std::string prefix_centr = prefix + "_cvwgt";
      //std::string prefix_wgt = "wgt_"+prefix;
      std::string prefix_wgt = prefix;

	// saving this, not sure what special case it is handling.
        //if (prefix == "EbFSLepMomShift"){
	//
        //    prefix_centr = prefix + "_cvvar";
        //    prefix_wgt = "var_"+prefix;
	//
        //}

	// This is creating new (empty) branches by name
        ch1->SetBranchStatus((prefix + "_nshifts").c_str(), 1);
        //ch1->SetBranchStatus((prefix_centr).c_str(), 1);
        ch1->SetBranchStatus((prefix_wgt).c_str(), 1);

        nshiftsMap[prefix] = 7;
        cvwgtMap[prefix] = 1.0;
        wgtMap[prefix] = nullptr;  // Initialize to nullptr
        priorMap[prefix] = 0;
        sigmaMap[prefix] = 1;
	// Rik commented these out, they are handling another special case.
	// We will eventually have special cases so I don't want to lose this.
        //if (prefix == "MaCCRES"){ priorMap[prefix] = -0.36; sigmaMap[prefix] = 0.0900056; }
        //if (prefix == "NR_nu_np_CC_1Pi"){ priorMap[prefix] = -1.14; sigmaMap[prefix] = 0.200002; }        
        //if (prefix == "nuenuebar_xsec_ratio") priorMap[prefix] = 1;
        //if (prefix == "nuenumu_xsec_ratio") priorMap[prefix] = 1;

        ch1->SetBranchAddress((prefix + "_nshifts").c_str(), &nshiftsMap[prefix]);
        //ch1->SetBranchAddress((prefix_centr).c_str(), &cvwgtMap[prefix]);

        // Make sure to clean up old memory before allocating new array
	// This is suspicious, is it in the wrong place?  Or for safety?
        if (wgtMap[prefix] != nullptr) {
            delete[] wgtMap[prefix];  // Free previously allocated memory
            wgtMap[prefix] = nullptr;  // Reset to nullptr to prevent double deletion
        }

        // Only allocate if there are valid shifts
        if (nshiftsMap[prefix] > 0) {
            wgtMap[prefix] = new Double_t[nshiftsMap[prefix]];  // Allocate new memory for the array
            ch1->SetBranchAddress((prefix_wgt).c_str(), wgtMap[prefix]);  // Set the new branch address
        } else {
            std::cerr << "Warning: nshiftsMap[" << prefix << "] is zero or negative." << std::endl;
        }

	// Rik, at this point, we have essentially a new 7 element array, and its empty.

    }

    TTree* event_tree = ch1->CloneTree(0);  // Cloning structure only (no events)
    // I already turned off branches I didn't need, so this should be quite small now.

    event_tree->SetMaxVirtualSize(2E9);   //doesn't seem to help here, syntax changed?
    // These are the new branches that were not in the original file.
    // I added isCC above, why not here ?
    event_tree->Branch("POTScaledWeight", &POTScaledOscweight);
    event_tree->Branch("POT_generated",&POT_generated);
    event_tree->Branch("isNC", &isNC);
    event_tree->Branch("isRHC", &isRHC);
    event_tree->Branch("mode", &mode);
    // Force this for now, trying to debug things.
    event_tree->Branch("isCC", &isCC);
    //event_tree->SetBranchAddress("isCC", &isCC);

    // add file_idx for each file, not needed for MINERvA MC.
    //int file_idx = -1;
    //event_tree->Branch("file_idx", &file_idx, "file_idx/I");

    // This code turns that repackaged seven element array into a TGraph for Gundam.
    std::vector<TClonesArray *> response_splines;
    std::vector<TBranch *> branch_vector;

    for (const auto& prefix : branchPrefixes) {

        response_splines.push_back(new TClonesArray("TGraph", 1));
        branch_vector.push_back(event_tree->Branch((prefix+"_TGraph").c_str(), "TClonesArray",
						   response_splines.data()[(int)(response_splines.size() -1)], 256000, 0));

    }

    std::cout<<"response_splines size: " << response_splines.size() << std::endl;
    std::cout<<"branch_vector size:  " << branch_vector.size() << std::endl;

    // Get the number of entries in the chain
    int nentries = ch1->GetEntries();
    std::cout << "Copy " << nentries << " entries" << std::endl;
    for (Long64_t jentry = 0; jentry < nentries; ++jentry) {
        ch1->GetEntry(jentry);
        // Reset variables for each entry
        isNC = 0;
        isRHC = 0;
        POTScaledOscweight = 0.0;
        POT_generated = 0.0;

	// Placeholders leftover from the previous thing.
	isRHC = 0;
	POT_generated = 0.0;

        if (POT_generated>0){
            POTScaledOscweight = POT_desired * 1.0/ POT_generated;
        } else {
            POTScaledOscweight = 0.;
        }
	// Force these to be 1.0
	POT_generated = 1.0;
	POTScaledOscweight = 1.0;

	mode = mc_intType;
	isCC = nuHelicity;
	// Now actually finish the TGraph making ?
	// I did not see where the data from the original branches got moved to here.
	// Come back and figure this out.
	
        int parCount = -1;
        for (const auto& prefix : branchPrefixes) {
            parCount++;

            response_splines[parCount]->Clear();  // Clear the TClonesArray for the new event
            Xarray[prefix].clear();

            // Check for valid shifts before processing
            if (nshiftsMap[prefix] > 0) {

	      // This call does it?  The 
                fillArrayWithWeights(nshiftsMap[prefix], Xarray[prefix], nshiftsMap[prefix] / 2, priorMap[prefix], sigmaMap[prefix]);

                TClonesArray& arr_tmp = *response_splines[parCount];
                new(arr_tmp[0]) TGraph();  // Construct new TGraph in TClonesArray
                TGraph* graph = (TGraph*)(arr_tmp[0]);

                if (nshiftsMap[prefix] != 7) std::cout<<prefix<<": "<<nshiftsMap[prefix]<<std::endl;

                // Fill the graph with points
                for (size_t j = 0; j < (size_t)nshiftsMap[prefix]; j++) {
                    double x = Xarray[prefix][j];
                    double y;
		    
                    //if (prefix == "BeRPA_A") y = wgtMap[prefix][j];
		    // The MINERvA weights do not have a cvwgt in them.
                    //else y = wgtMap[prefix][j]*cvwgtMap[prefix];  // Now properly initialized

		    // Take this out!
		    y = wgtMap[prefix][j];//*cvwgtMap[prefix];  // Now properly initialized
		    //std::cout << "Prefix " << prefix << " jxy " << j << " " << x << " " << y << std::endl;
		    
		    // This is finally where one of the seven points is added to the TGraph.
		    // Work backward from here.
                    graph->SetPoint(j, x, y);
                }
                graph->SetName(prefix.c_str());
                graph->Sort();
            } else {
                std::cerr << "Skipping prefix: " << prefix << " due to zero or negative shifts." << std::endl;
            }
        }

        event_tree->Fill();
    }

    std::cout<<"Cleaning!"<<std::endl;

    outputFile->cd();
    //outputFile->WriteObject(event_tree, "event_tree");
    outputFile->WriteObject(event_tree, "MasterAnaDev");
    outputFile->Close();

}

int main(int argc, char* argv[]) {
    // Check if the correct number of arguments is provided
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input-file>" << std::endl;
        std::cerr << "    Arguments: " << argc << std::endl;
        std::cerr << "    input-file -- The file to be converted." << std::endl;
        return 1;
    }

    // Parse the command-line arguments
    std::string inputFile{argv[1]};            // Get the file to convert.

    // Call the main function to process the ROOT file
    CopyMCTree(inputFile);

    return 0;
}
