.global call_print
call_print:
    mov x8, #1
    svc #0
    ret

.global call_exit
call_exit:
    mov x8, #2
    svc #0

.global call_ticks
call_ticks:
    mov x8, #3
    svc #0
    ret
