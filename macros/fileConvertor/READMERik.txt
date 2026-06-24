My version of the code is extensiely commented.

Because I'm pretty sure we are going to copy these methods
to make the tree within the MINERvA framework,
I cut out all the oscillation parameter things.
When we eventually get back to that, we can still
look up how GUNDAM-DUNE choose to do it
and copy as much as we want.

These are the command to build and run

g++ -o prepareGundamMCTree_MaCh3Input prepareGundamMCTree_MaCh3Input.cpp -I$(root-config --incdir) $(root-config --libs) -std=c++17

./prepareGundamMCTree_MaCh3Input $selected_file

./prepareGundamMCTree_MaCh3Input /datalocal/minerva/MinervaTuplesP8/mc/tinymc_me1N/MasterAnaDev_mc_AnaTuple_run00113270_Playlist.root

prepareGundamMCTree_MaCh3Input "../../files/MasterAnaDev_mc_AnaTuple_run00113270_Playlist.root"
