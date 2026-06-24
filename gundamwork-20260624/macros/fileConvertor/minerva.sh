
g++ -o prepareGundamMCTree_MaCh3Input prepareGundamMCTree_MaCh3Input.cpp -I$(root-config --incdir) $(root-config --libs) -std=c++17

./prepareGundamMCTree_MaCh3Input /datalocal/minerva/MinervaTuplesP8/mc/tinymc_me1N/MasterAnaDev_mc_AnaTuple_run00113270_Playlist.root
