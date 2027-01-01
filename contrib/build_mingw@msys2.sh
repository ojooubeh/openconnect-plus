#
# Sample build script & release package preparation for OpenConnect-GUI project
# with UCRT64 on MSYS2 toolchain
#
# It should be used only as illustration how to build application
# and create an installer package
#
# (c) 2016-2021, Lubomir Carik
#

SAVE_PWD=$(pwd)
BUILD_TYPE="${BUILD_TYPE:-Debug}"
BUILD_DIR="${BUILD_DIR:-build-$MSYSTEM/openconnect-gui}"
TARGET="${TARGET:-package}"

if [ -n "${SIGN_EXE}" ];then
EXTRA_BUILD_OPTS="${EXTRA_BUILD_OPTS} -DSIGN_EXE=${SIGN_EXE}"
fi

case "$MSYSTEM" in
    UCRT64) MINGW_PACKAGE_PREFIX=mingw-w64-ucrt-x86_64 ;;
    *) echo "Use the MSYS2 UCRT64 environment for reproducible Windows x64 builds." >&2; exit 1 ;;
esac

#root directory is the parent of the directory containing the build script
ROOT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}")/.." >/dev/null 2>&1 && pwd )"

#sanity check for root dir
if [ ! -d ${ROOT_DIR}/external ]; then
    echo "Root Directory not set correctly: ${ROOT_DIR}"
    exit 1
fi

echo "Starting under $MSYSTEM build environment ($ROOT_DIR)..."

if [ "$1" == "--head" ]; then
    export OC_TAG=master
else
    export OC_TAG=v9.21
fi

echo "======================================================================="
echo " Installing Signing dependencies..."
echo "======================================================================="

pacman --needed --noconfirm -S \
	zip \
	unzip \
	coreutils \
	${MINGW_PACKAGE_PREFIX}-curl

if [ -z "$QT6" ];then
    echo "======================================================================="
    echo " Installing CMake / QT6 dependencies..."
    echo "======================================================================="

    pacman --needed --noconfirm -S \
        ${MINGW_PACKAGE_PREFIX}-cmake \
        ${MINGW_PACKAGE_PREFIX}-nsis \
        ${MINGW_PACKAGE_PREFIX}-qt6-base \
        ${MINGW_PACKAGE_PREFIX}-qt6-scxml
fi

echo "======================================================================="
echo " Preparing sandbox..."
echo "======================================================================="
[ -d "${BUILD_DIR}" ] || mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

set -e

echo "======================================================================="
echo " Generating project..."
echo "======================================================================="
cmake -G "MinGW Makefiles" \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -Dopenconnect-TAG=${OC_TAG} \
    ${EXTRA_BUILD_OPTS} \
    -S ${ROOT_DIR} -B .

echo "======================================================================="
echo " Compiling..."
echo "======================================================================="
CORES=$(getconf _NPROCESSORS_ONLN)
cmake --build . --config "$BUILD_TYPE" -- -j${CORES}

echo "======================================================================="
echo " Packaging..."
echo "======================================================================="
cmake --build . --config "$BUILD_TYPE" --target ${TARGET} -- -j${CORES}

if [ "${SIGN_EXE}" = "true" ];then
    set -e
    for file in openconnect-gui*.exe;do
	if [[ $file != openconnect-gui*signed*.exe ]]; then
            ${ROOT_DIR}/contrib/sign.sh "${file}"
            sha512sum "${file}" > "${file}.sha512"
        fi
    done
    set +e
fi

cd ${SAVE_PWD}
