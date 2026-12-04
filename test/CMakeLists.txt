include(CTest)

add_executable(CIriHelper_testa
	testa.c
)
target_link_libraries(CIriHelper_testa
	CIriHelper
)

set(testsuffix "CIriHelper::")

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
