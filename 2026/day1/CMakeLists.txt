add_executable( 2026-day1 2026-day1.cpp )
#set_target_properties(2026-day1 PROPERTIES DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions( 2026-day1 PUBLIC "INPUTDIR=${CMAKE_CURRENT_SOURCE_DIR}" )