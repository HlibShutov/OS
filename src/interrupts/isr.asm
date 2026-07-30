section .text

global divide_by_zero_exception
extern divide_by_zero_handler

divide_by_zero_exception:
    pushad
    cld
    call divide_by_zero_handler
    popad
    iret
