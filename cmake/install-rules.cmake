install(
    TARGETS jobrunner_exe
    RUNTIME COMPONENT jobrunner_Runtime
)

if(PROJECT_IS_TOP_LEVEL)
  include(CPack)
endif()
