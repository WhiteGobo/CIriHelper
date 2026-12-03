include(FetchContent)

FetchContent_Declare(
	hashtable
	GIT_REPOSITORY https://github.com/WhiteGobo/hashtable
	#CMAKE_CACHE_ARGS -DBUILD_SHARED_LIBS=OFF
	FIND_PACKAGE_ARGS
	#OVERRIDE_FIND_PACKAGE
)
FetchContent_MakeAvailable(hashtable)
