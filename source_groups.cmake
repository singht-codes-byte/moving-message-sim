set(PROJECT_SOURCES
    src/main.cpp
	src/MenuContext.cpp
	src/MovingMessageHandler.cpp
	src/MovingMessageComposer.cpp
	src/FontManager.cpp
	src/RayButton.cpp
)
source_group("Source Files"    FILES        ${PROJECT_SOURCES})

set(PROJECT_HEADERS
    src/hfont.h
	src/MenuContext.h
	src/MovingMessageHandler.h
	src/MovingMessageComposer.h
	src/FontManager.h
	src/RayButton.h
)
source_group("Header Files"    FILES        ${PROJECT_HEADERS})
