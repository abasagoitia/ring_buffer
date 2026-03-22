include(FetchContent)

fetchcontent_declare(debugging
    GIT_REPOSITORY git@gitlab.com:en_utils/debugging.git
    GIT_TAG main
)

fetchcontent_makeavailable(debugging)