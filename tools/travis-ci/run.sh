#!/bin/bash

# This script executes the script step when running under travis-ci

#if cygwin, check path
case ${MACHTYPE} in
	*cygwin*) CI_CI_IS_CYGWIN=1;;
	*) ;;
esac

# Hack for appveyor to get GNU find in path before windows one.
export PATH=$(dirname ${BASH}):$PATH

# Set-up some bash options
set -o nounset   ## set -u : exit the script if you try to use an uninitialised variable
set -o errexit   ## set -e : exit the script if any statement returns a non-true return value
set -o pipefail  ## Fail on error in pipe

function cipath ()
{
	if [ "${CI_CI_IS_CYGWIN:-}" == "1" ]; then
		cygpath $1 "$2"
	else
		echo "$2"
	fi
}

# ABI check is done by abi-check.sh
if [ "${CI_CI_ABI_CHECK:-}" == "1" ]; then
	exit 0
fi

if [ "${CI_CI_CC:-}" != "" ]; then
    export CC=${CI_CI_CC}
    echo "Using ${CC}"
fi

if [ "${CI_CI_CXX:-}" != "" ]; then
    export CXX=${CI_CI_CXX}
    echo "Using ${CXX}"
fi

# Set-up some variables
if [ "${CI_CI_BUILD_CONFIGURATION:-}" == "" ]; then
	export CI_CI_BUILD_CONFIGURATION=Release #default
fi
CI_SOURCE_DIR=$(cd $(dirname $0)/../.. && pwd)

if [ "${CI_DO_SUBMIT:-}" == "" ]; then
	CI_DO_SUBMIT=0 # Do not flood cdash by default
fi

if [ "${GITHUB_REPOSITORY:-}" != "" ]; then
	CI_OWNER=$(echo "${GITHUB_REPOSITORY}" | sed 's/\(^.*\)\/.*/\1/')
	CI_SITE="${CI_OWNER}.gha"
elif [ "${TRAVIS_REPO_SLUG:-}" != "" ]; then
	CI_OWNER=$(echo "${TRAVIS_REPO_SLUG}" | sed 's/\(^.*\)\/.*/\1/')
	CI_SITE="${CI_OWNER}.travis-ci.org"
elif [ "${APPVEYOR_REPO_NAME:-}" != "" ]; then
	CI_OWNER=$(echo "${APPVEYOR_REPO_NAME}" | sed 's/\(^.*\)\/.*/\1/')
	CI_SITE="${CI_OWNER}.appveyor.com"
else
	CI_SITE="$(hostname)"
fi

if [ "${CI_OWNER:-}" == "uclouvain" ]; then
    CI_DO_SUBMIT=1
fi

if [ "${RUNNER_OS:-}" != "" ]; then
    if [ "${RUNNER_OS:-}" == "Linux" ]; then
        CI_SHORT_OS_NAME=linux
    elif [ "${RUNNER_OS:-}" == "Windows" ]; then
        CI_SHORT_OS_NAME=windows
    elif [ "${RUNNER_OS:-}" == "macOS" ]; then
        CI_SHORT_OS_NAME=osx
    else
        echo "Unhandled RUNNER_OS = ${RUNNER_OS:-}"; exit 1
    fi
elif [ "${TRAVIS_OS_NAME:-}" != "" ]; then
  CI_SHORT_OS_NAME="${${TRAVIS_OS_NAME:-}}"
else
  # Let's guess OS for testing purposes
	echo "Guessing OS"
	if uname -s | grep -i Darwin &> /dev/null; then
		CI_SHORT_OS_NAME=osx
	elif uname -s | grep -i Linux &> /dev/null; then
		CI_SHORT_OS_NAME=linux
	elif uname -s | grep -i CYGWIN &> /dev/null; then
		CI_SHORT_OS_NAME=windows
	elif uname -s | grep -i MINGW &> /dev/null; then
		CI_SHORT_OS_NAME=windows
	elif [ "${APPVEYOR:-}" == "True" ]; then
		CI_SHORT_OS_NAME=windows
	else
		echo "Failed to guess OS"; exit 1
	fi
	echo "${CI_SHORT_OS_NAME}"
fi

if [ "${CI_SHORT_OS_NAME}" == "osx" ]; then
	CI_OS_NAME=$(sw_vers -productName | tr -d ' ')$(sw_vers -productVersion | sed 's/\([^0-9]*\.[0-9]*\).*/\1/')
	CI_CC_VERSION=$(xcodebuild -version | grep -i xcode)
	CI_CC_VERSION=xcode${CI_CC_VERSION:6}
elif [ "${CI_SHORT_OS_NAME}" == "linux" ]; then
	CI_OS_NAME=linux
	if which lsb_release > /dev/null; then
		CI_OS_NAME=$(lsb_release -si)$(lsb_release -sr | sed 's/\([^0-9]*\.[0-9]*\).*/\1/')
	fi
	if [ "${CC:-}" == "" ]; then
		# default to gcc
		export CC=gcc
		echo "Defaulting to CC=gcc"
	fi
	if [ -z "${CC##*gcc*}" ]; then
		CI_CC_VERSION=$(${CC} --version | head -1 | sed 's/.*\ \([0-9.]*[0-9]\)/\1/')
		if [ -z "${CC##*mingw*}" ]; then
			CI_CC_VERSION=mingw${CI_CC_VERSION}
			# disable testing for now
			export CI_CI_SKIP_TESTS=1
		else
			CI_CC_VERSION=gcc${CI_CC_VERSION}
		fi
	elif [ -z "${CC##*clang*}" ]; then
		CI_CC_VERSION=clang$(${CC} --version | grep version | sed 's/.*version \([^0-9.]*[0-9.]*\).*/\1/')
	else
		echo "Compiler not supported: ${CC}"; exit 1
	fi
	if [ "${CI_CI_INSTRUCTION_SETS-:}" == "-mavx2" ]; then
		AVX2_AVAIL=1
		cat /proc/cpuinfo | grep avx2 >/dev/null || AVX2_AVAIL=0
		if [[ "${AVX2_AVAIL}" == "1" ]]; then
			echo "AVX2 available on CPU"
		else
			echo "AVX2 not available on CPU. Disabling tests"
			cat /proc/cpuinfo  | grep flags | head -n 1
			export CI_CI_SKIP_TESTS=1
		fi
        fi
elif [ "${CI_SHORT_OS_NAME}" == "windows" ]; then
	CI_OS_NAME=windows
	if which cl > /dev/null; then
		CI_CL_VERSION=$(cl 2>&1 | grep Version | sed 's/.*Version \([0-9]*\).*/\1/')
		if [ ${CI_CL_VERSION} -eq 19 ]; then
			CI_CC_VERSION=vs2015
		elif [ ${CI_CL_VERSION} -eq 18 ]; then
			CI_CC_VERSION=vs2013
		elif [ ${CI_CL_VERSION} -eq 17 ]; then
			CI_CC_VERSION=vs2012
		elif [ ${CI_CL_VERSION} -eq 16 ]; then
			CI_CC_VERSION=vs2010
		elif [ ${CI_CL_VERSION} -eq 15 ]; then
			CI_CC_VERSION=vs2008
		elif [ ${CI_CL_VERSION} -eq 14 ]; then
			CI_CC_VERSION=vs2005
		else
			CI_CC_VERSION=vs????
		fi
	fi
	if [ "${CI_CI_INSTRUCTION_SETS-:}" == "/arch:AVX2" ]; then
		cl $PWD/tools/travis-ci/detect-avx2.c
		if ./detect-avx2.exe; then
			echo "AVX2 available on CPU"
		else
			echo "AVX2 not available on CPU. Disabling tests"
			export CI_CI_SKIP_TESTS=1
		fi
	fi
else
	echo "OS not supported: ${CI_SHORT_OS_NAME}"; exit 1
fi

if [ "${CI_CI_ARCH:-}" == "" ]; then
	echo "Guessing build architecture"
	MACHINE_ARCH=$(uname -m)
	if [ "${MACHINE_ARCH}" == "x86_64" ]; then
		export CI_CI_ARCH=x86_64
	fi
	echo "${CI_CI_ARCH}"
fi

if [ "${GITHUB_HEAD_REF:-}" != "" ]; then
    CI_BRANCH=${GITHUB_HEAD_REF}
elif [ "${TRAVIS_BRANCH:-}" != "" ]; then
    CI_BRANCH=${TRAVIS_BRANCH}
elif [ "${APPVEYOR_REPO_BRANCH:-}" != "" ]; then
    CI_BRANCH=${APPVEYOR_REPO_BRANCH}
else
    echo "Guessing branch"
    CI_BRANCH=$(git -C ${CI_SOURCE_DIR} branch | grep '*' | tr -d '*[[:blank:]]')
fi

CI_BUILDNAME=${CI_OS_NAME}-${CI_CC_VERSION}-${CI_CI_ARCH}-${CI_BRANCH}
CI_BUILDNAME_TEST=${CI_OS_NAME}-${CI_CC_VERSION}-${CI_CI_ARCH}
if [ "${CI_CI_INSTRUCTION_SETS-:}" == "/arch:AVX2" ]; then
	CI_BUILDNAME=${CI_BUILDNAME}-avx2
	CI_BUILDNAME_TEST=${CI_BUILDNAME_TEST}-avx2
fi
if [ "${GITHUB_EVENT_NAME:-}" = "pull_request" ]; then
    PULL_REQUEST_NUMBER=$(echo $GITHUB_REF | awk 'BEGIN { FS = "/" } ; { print $3 }')
	CI_BUILDNAME=${CI_BUILDNAME}-${PULL_REQUEST_NUMBER}
elif [ "${TRAVIS_PULL_REQUEST:-}" != "false" ] && [ "${TRAVIS_PULL_REQUEST:-}" != "" ]; then
	CI_BUILDNAME=${CI_BUILDNAME}-pr${TRAVIS_PULL_REQUEST}
elif [ "${APPVEYOR_PULL_REQUEST_NUMBER:-}" != "" ]; then
	CI_BUILDNAME=${CI_BUILDNAME}-pr${APPVEYOR_PULL_REQUEST_NUMBER}
fi
CI_BUILDNAME=${CI_BUILDNAME}-${CI_CI_BUILD_CONFIGURATION}-3rdP
CI_BUILDNAME_TEST=${CI_BUILDNAME_TEST}-${CI_CI_BUILD_CONFIGURATION}-3rdP
if [ "${CI_CI_ASAN:-}" == "1" ]; then
	CI_BUILDNAME=${CI_BUILDNAME}-ASan
	CI_BUILDNAME_TEST=${CI_BUILDNAME_TEST}-ASan
fi

if [ "${CI_NONCOMMERCIAL:-}" == "1" ] && [ "${CI_CI_SKIP_TESTS:-}" != "1" ] && [ -d kdu ]; then
	echo "
Testing will use Kakadu trial binaries. Here's the copyright notice from kakadu:
Copyright is owned by NewSouth Innovations Pty Limited, commercial arm of the UNSW Australia in Sydney.
You are free to trial these executables and even to re-distribute them,
so long as such use or re-distribution is accompanied with this copyright notice and is not for commercial gain.
Note: Binaries can only be used for non-commercial purposes.
"
fi

set -x
# This will print configuration
# travis-ci doesn't dump cmake version in system info, let's print it 
cmake --version

export CI_SHORT_OS_NAME=${CI_SHORT_OS_NAME}
export CI_SITE=${CI_SITE}
export CI_BUILDNAME=${CI_BUILDNAME}
export CI_SOURCE_DIR=$(cipath -m ${CI_SOURCE_DIR})
export CI_BINARY_DIR=$(cipath -m ${PWD}/build)
export CI_BUILD_CONFIGURATION=${CI_CI_BUILD_CONFIGURATION}
export CI_DO_SUBMIT=${CI_DO_SUBMIT}

if [ "${CI_SKIP_REBUILD:-}" != "1" ]; then
    ctest -S ${CI_SOURCE_DIR}/tools/ctest_scripts/travis-ci.cmake -V || true
fi
# ctest will exit with various error codes depending on version.
# ignore ctest exit code & parse this ourselves
set +x



if [ "${CI_CI_CHECK_STYLE:-}" == "1" ]; then
    export CISTYLE=${PWD}/scripts/cistyle
    export PATH=${HOME}/.local/bin:${PATH}
    scripts/verify-indentation.sh
fi


# Deployment if needed
#---------------------
if [ "${TRAVIS_TAG:-}" != "" ]; then
    CI_TAG_NAME=${TRAVIS_TAG}
elif [ "${APPVEYOR_REPO_TAG:-}" == "true" ]; then
    CI_TAG_NAME=${APPVEYOR_REPO_TAG_NAME}
elif test $(git describe --exact-match --tags 2>/dev/null); then
    CI_TAG_NAME="$(git describe --exact-match --tags)"
else
    CI_TAG_NAME=""
fi
if [ "${CI_CI_INCLUDE_IF_DEPLOY:-}" == "1" ] && [ "${CI_TAG_NAME:-}" != "" ]; then
#if [ "${CI_CI_INCLUDE_IF_DEPLOY:-}" == "1" ]; then
	CI_CI_DEPLOY=1		# unused for now
	CI_CUR_DIR=${PWD}
	if [ "${CI_SHORT_OS_NAME:-}" == "linux" ]; then
		CI_PACK_GENERATOR="TGZ" # ZIP generator currently segfaults on linux
	else
		CI_PACK_GENERATOR="ZIP"
	fi
	CI_PACK_NAME="openci-${CI_TAG_NAME}-${CI_SHORT_OS_NAME}-${CI_CI_ARCH}"
	cd ${CI_BINARY_DIR}
	cmake -D CPACK_GENERATOR:STRING=${CI_PACK_GENERATOR} -D CPACK_PACKAGE_FILE_NAME:STRING=${CI_PACK_NAME} ${CI_SOURCE_DIR}
	cd ${CI_CUR_DIR}
	cmake --build ${CI_BINARY_DIR} --target package
	echo "ready to deploy $(ls ${CI_BINARY_DIR}/${CI_PACK_NAME}*) to GitHub releases"
	if [ "${APPVEYOR_REPO_TAG:-}" == "true" ]; then
		appveyor PushArtifact "${CI_BINARY_DIR}/${CI_PACK_NAME}.zip"
	fi
else
	CI_CI_DEPLOY=0
fi

# let's parse configure/build/tests for failure

echo "
Parsing logs for failures
"
CI_CI_RESULT=0

# 1st configure step
CI_CONFIGURE_XML=$(find build -path 'build/Testing/*' -name 'Configure.xml')
if [ ! -f "${CI_CONFIGURE_XML}" ]; then
	echo "No configure log found"
	CI_CI_RESULT=1
else
	if ! grep '<ConfigureStatus>0</ConfigureStatus>' ${CI_CONFIGURE_XML} &> /dev/null; then
		echo "Errors were found in configure log"
		CI_CI_RESULT=1
	fi
fi

# 2nd build step
# We must have one Build.xml file
CI_BUILD_XML=$(find build -path 'build/Testing/*' -name 'Build.xml')
if [ ! -f "${CI_BUILD_XML}" ]; then
	echo "No build log found"
	CI_CI_RESULT=1
else
	if grep '<Error>' ${CI_BUILD_XML} &> /dev/null; then
		echo "Errors were found in build log"
		CI_CI_RESULT=1
	fi
fi

if [ ${CI_CI_RESULT} -ne 0 ]; then
	# Don't trash output with failing tests when there are configure/build errors
	exit ${CI_CI_RESULT}
fi

if [ "${CI_CI_SKIP_TESTS:-}" != "1" ]; then
	CI_TEST_XML=$(find build -path 'build/Testing/*' -name 'Test.xml')
	if [ ! -f "${CI_TEST_XML}" ]; then
		echo "No test log found"
		CI_CI_RESULT=1
	else
		echo "Parsing tests for new/unknown failures"
		# 3rd test step
		CI_FAILEDTEST_LOG=$(find build -path 'build/Testing/Temporary/*' -name 'LastTestsFailed_*.log')
		if [ -f "${CI_FAILEDTEST_LOG}" ]; then
			awk -F: '{ print $2 }' ${CI_FAILEDTEST_LOG} > failures.txt
			while read FAILEDTEST; do
				# Start with common errors
				if grep -x "${FAILEDTEST}" $(cipath -u ${CI_SOURCE_DIR})/tools/travis-ci/knownfailures-all.txt > /dev/null; then
					continue
				fi
				if [ -f $(cipath -u ${CI_SOURCE_DIR})/tools/travis-ci/knownfailures-${CI_BUILDNAME_TEST}.txt ]; then
					if grep -x "${FAILEDTEST}" $(cipath -u ${CI_SOURCE_DIR})/tools/travis-ci/knownfailures-${CI_BUILDNAME_TEST}.txt > /dev/null; then
						continue
					fi
				fi
				echo "${FAILEDTEST}"
				CI_CI_RESULT=1
			done < failures.txt
		fi
	fi
	
	if [ ${CI_CI_RESULT} -eq 0 ]; then
		echo "No new/unknown test failure found
		"
	else
		echo "
New/unknown test failure found!!! You may need to update/create tools/travis-ci/knownfailures-${CI_BUILDNAME_TEST}.txt
	"
	fi
	
	# 4th memcheck step
	CI_MEMCHECK_XML=$(find build -path 'build/Testing/*' -name 'DynamicAnalysis.xml')
	if [ -f "${CI_MEMCHECK_XML}" ]; then
		if grep '<Defect Type' ${CI_MEMCHECK_XML} 2> /dev/null; then
			echo "Errors were found in dynamic analysis log"
			CI_CI_RESULT=1
		fi
	fi
fi

if [ "${CI_CI_BUILD_FUZZERS:-}" == "1" ]; then
    cd tests/fuzzers
    make
    cd ../..
fi

if [ "${CI_CI_PERF_TESTS:-}" == "1" ]; then
    cd tests/performance
    echo "Running performance tests on current version (dry-run)"
    PATH=../../build/bin:$PATH python ./perf_test.py
    echo "Running performance tests on current version"
    PATH=../../build/bin:$PATH python ./perf_test.py -o /tmp/new.csv
    if [ "${CI_NONCOMMERCIAL:-}" == "1" ] && [ -d ../../kdu ]; then
        echo "Running performances tests with Kakadu"
        LD_LIBRARY_PATH=../../kdu PATH=../../kdu::$PATH python ./perf_test.py -kakadu -o /tmp/kakadu.csv
        echo "Comparing current version with Kakadu"
        python compare_perfs.py /tmp/kakadu.csv /tmp/new.csv || true
    fi
    cd ../..

    REF_VERSION=master
    if [ "${TRAVIS_PULL_REQUEST:-false}" == "false" -a "${GITHUB_EVENT_NAME:-}" != "pull_request" ]; then
        REF_VERSION=v2.1.2
    fi
    if [ ! -d ref_ci ]; then
        git clone https://github.com/uclouvain/openci ref_ci
    fi
    echo "Building reference version (${REF_VERSION})"
    cd ref_ci
    git checkout ${REF_VERSION}
    mkdir -p build
    cd build
    cmake .. -DCMAKE_BUILD_TYPE=${CI_BUILD_CONFIGURATION}
    make -j3
    cd ../..
    cd tests/performance
    echo "Running performance tests on ${REF_VERSION} version (dry-run)"
    PATH=../../ref_ci/build/bin:$PATH python ./perf_test.py
    echo "Running performance tests on ${REF_VERSION} version"
    PATH=../../ref_ci/build/bin:$PATH python ./perf_test.py -o /tmp/ref.csv
    echo "Comparing current version with ${REF_VERSION} version"
    # we should normally set CI_CI_RESULT=1 in case of failure, but
    # this is too unreliable
    python compare_perfs.py /tmp/ref.csv /tmp/new.csv || true
    cd ../..
fi

if [ "${CI_CI_PROFILE:-}" == "1" ]; then
    rm -rf build_gprof
    mkdir build_gprof
    cd build_gprof
    # We need static linking for gprof
    cmake "-DCMAKE_C_FLAGS=-pg -O3" -DCMAKE_EXE_LINKER_FLAGS=-pg -DCMAKE_SHARED_LINKER_FLAGS=-pg -DBUILD_SHARED_LIBS=OFF ..
    make -j3
    cd ..
    build_gprof/bin/ci_decompress -i data/input/nonregression/kodak_2layers_lrcp.j2c -o out.tif > /dev/null
    echo "Most CPU consuming functions:"
    gprof build_gprof/bin/ci_decompress gmon.out | head || true

    rm -f massif.out.*
    valgrind --tool=massif build/bin/ci_decompress -i data/input/nonregression/kodak_2layers_lrcp.j2c -o out.tif >/dev/null 2>/dev/null
    echo ""
    echo "Memory consumption profile:"
    python tests/profiling/filter_massif_output.py massif.out.*
fi

exit ${CI_CI_RESULT}
