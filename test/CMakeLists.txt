include(CTest)

add_executable(CIriHelper_testa
	testa.c
)
target_link_libraries(CIriHelper_testa
	CIriHelper
)

add_executable(CIriHelper_test_termlist
	test_termlist.c
)
target_link_libraries(CIriHelper_test_termlist
	CIriHelper
)

add_executable(CIriHelper_test_n3
	test_n3.c
)
target_link_libraries(CIriHelper_test_n3
	CIriHelper
)

set(testsuffix "CIriHelper::")

foreach(x IN ITEMS "00" "01")
	set(testname "${testsuffix}termlist${x}")
	add_test(NAME "${testname}" COMMAND CIriHelper_test_termlist
		ARGS
		"--test${x}"
	)
	set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")
endforeach()


foreach(x IN ITEMS "00" "01" "02" "03")
	set(testname "${testsuffix}prefixmap${x}")
	add_test(NAME "${testname}" COMMAND CIriHelper_testa
		ARGS
		"--test${x}"
	)
	set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")
endforeach()

foreach(x IN ITEMS "00")
	set(testname "${testsuffix}n3-${x}")
	add_test(NAME "${testname}" COMMAND CIriHelper_test_n3
		ARGS
		"--test${x}"
	)
	set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")
endforeach()
