# Runs the contrast tool on known pairs: cmake -DTOOL=<tool> -DWORK=<dir> -P <this>.
function(run_contrast input expected_status expected_output)
    file(WRITE "${WORK}/contrast_input.txt" "${input}")
    execute_process(COMMAND "${TOOL}" INPUT_FILE "${WORK}/contrast_input.txt"
        RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE errors)
    if(NOT status EQUAL expected_status OR NOT "${output}${errors}" MATCHES "${expected_output}")
        message(FATAL_ERROR "Input '${input}' gave ${status}: ${output}${errors}")
    endif()
endfunction()

run_contrast("#000000 ffffff body text\n" 0 "pass wcag=21\\.00 apca=106\\.0 #000000 on #ffffff text body text")
run_contrast("777777 ffffff\n" 1 "fail wcag=4\\.48")
run_contrast("777777 ffffff large Title\n" 0 "pass wcag=4\\.48 [^\n]* large Title")
run_contrast("000000 00000000,ffffff ui\n" 0 "pass wcag=21\\.00 [^\n]* ui")
run_contrast("00000000 ffffff\n" 1 "fail wcag=1\\.00 [^\n]* #ffffff on #ffffff")
run_contrast("\n000000 ffffff\n777777 ffffff\n" 1 "pass [^\n]*\nfail ")
run_contrast("000000\n" 2 "line 1: expected")
run_contrast("000000 ffffff80\n" 2 "line 1: expected")
run_contrast("00000 ffffff\n" 2 "line 1: expected")
