
include(GoogleTest)

file(GLOB_RECURSE RAILC_Lib_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
# --- Build executable ---
add_library(RailC_Lib ${RAILC_Lib_SOURCES})
set_target_properties(RailC_Lib PROPERTIES FOLDER "Rainfall/RAIL")
target_include_directories(RailC_Lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(RailC_Lib
    PUBLIC
        #Taskflow::Taskflow
        Boost::headers
        Boost::bimap
        Boost::math
        Boost::static_string
        Boost::graph
        ${LLVM_LIBS}
)
add_executable(RailC "${CMAKE_CURRENT_SOURCE_DIR}/tools/RailC.cpp")
set_target_properties(RailC PROPERTIES FOLDER "Rainfall/RAIL")
target_link_libraries(RailC PRIVATE RailC_Lib)



add_executable(RailC_Tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/Tests.cpp")
set_target_properties(RailC_Tests PROPERTIES FOLDER "Rainfall/RAIL")
target_link_libraries(RailC_Tests PRIVATE RailC_Lib gtest gmock)

gtest_discover_tests(RailC_Tests)

# Optional labels for filtering in ctest
set_tests_properties(${RailC_Tests} PROPERTIES LABELS "RailC")
