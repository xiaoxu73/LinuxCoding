# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-src"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-build"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/tmp"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/src"
  "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/xujiacheng/LinuxCoding/homework2/build/_deps/googletest-subbuild/googletest-populate-prefix/src/googletest-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
