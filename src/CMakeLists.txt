set(includepath ${CMAKE_CURRENT_SOURCE_DIR})

add_library(CIriHelper SHARED
	CIriHelper.h
	CIriHelper_TermMap.h
	CIriHelper_PrefixMap.h
	CIriHelper_N3.h
	prefixmap.c
	termmap.c
	termlist.c
	n3.c
)

target_link_libraries(CIriHelper PUBLIC
	hashtable
)

target_include_directories(CIriHelper PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
)

target_include_directories(CIriHelper PUBLIC
	"${includepath}"
)
