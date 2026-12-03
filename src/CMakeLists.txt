set(includepath ${CMAKE_CURRENT_SOURCE_DIR})

add_library(CIriHelper SHARED
	CIriHelper.h
	prefixmap.c
)

target_link_libraries(CIriHelper
	hashtable
)

target_include_directories(CIriHelper PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
)

target_include_directories(CIriHelper PUBLIC
	"${includepath}"
)
