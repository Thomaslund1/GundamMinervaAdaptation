source /usr/local/physics/hep/root-6.30.10.Opt/bin/thisroot.sh
export GUNDAM_BASE="/usr/local/physics/hep/gundam-20260601"
export INSTALL_DIR="$GUNDAM_BASE/install"
export BUILD_DIR="$GUNDAM_BASE/build/"
export REPO_DIR="$GUNDAM_BASE/gundam/"

#cmake -D CMAKE_INSTALL_PREFIX:PATH=$INSTALL_DIR -D CMAKE_BUILD_TYPE=Release $REPO_DIR/.
#make install -j4

export PATH="$INSTALL_DIR/bin:$PATH"
export LD_LIBRARY_PATH="$INSTALL_DIR/lib:$LD_LIBRARY_PATH"

export WORK_DIR=`pwd`
export GUNDAM_FILES="$WORK_DIR/files"
