# CMake generated Testfile for 
# Source directory: E:/app/VEXUS
# Build directory: E:/app/VEXUS/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(vcore_tests "E:/app/VEXUS/build/Debug/vcore_tests.exe")
  set_tests_properties(vcore_tests PROPERTIES  _BACKTRACE_TRIPLES "E:/app/VEXUS/CMakeLists.txt;24;add_test;E:/app/VEXUS/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(vcore_tests "E:/app/VEXUS/build/Release/vcore_tests.exe")
  set_tests_properties(vcore_tests PROPERTIES  _BACKTRACE_TRIPLES "E:/app/VEXUS/CMakeLists.txt;24;add_test;E:/app/VEXUS/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(vcore_tests "E:/app/VEXUS/build/MinSizeRel/vcore_tests.exe")
  set_tests_properties(vcore_tests PROPERTIES  _BACKTRACE_TRIPLES "E:/app/VEXUS/CMakeLists.txt;24;add_test;E:/app/VEXUS/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(vcore_tests "E:/app/VEXUS/build/RelWithDebInfo/vcore_tests.exe")
  set_tests_properties(vcore_tests PROPERTIES  _BACKTRACE_TRIPLES "E:/app/VEXUS/CMakeLists.txt;24;add_test;E:/app/VEXUS/CMakeLists.txt;0;")
else()
  add_test(vcore_tests NOT_AVAILABLE)
endif()
