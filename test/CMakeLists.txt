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

set(testsuffix "CIriHelper::")

foreach(x IN ITEMS "00" "01")
	set(testname "${testsuffix}termlist${x}")
	add_test(NAME "${testname}" COMMAND CIriHelper_test_termlist
		ARGS
		"--test${x}"
	)
	set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")
endforeach()


set(testname "${testsuffix}test00")
add_test(NAME "${testname}" COMMAND CIriHelper_testa
	ARGS
	"--test00"
)
set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")

set(testname "${testsuffix}test01")
add_test(NAME "${testname}" COMMAND CIriHelper_testa
	ARGS
	"--test01"
)
set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")

set(testname "${testsuffix}test02")
add_test(NAME "${testname}" COMMAND CIriHelper_testa
	ARGS
	"--test02"
)
set_property(TEST ${testname} PROPERTY LABELS "CIriHelper")
