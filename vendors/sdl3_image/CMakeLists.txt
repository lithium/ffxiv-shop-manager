include(FetchContent)

FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG        release-3.2.0
)

FetchContent_MakeAvailable(SDL3_image)
