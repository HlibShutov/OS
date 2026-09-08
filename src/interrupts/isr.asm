section .text


; some exceptions also push error code, so generic handler doesnt support this, I will fix it while implementing real handlers
global not_implemented_exception
extern not_implemented_exception_handler
not_implemented_exception:
    pushad
    cld
    push ESP
    call not_implemented_exception_handler
    add esp, 4
    popad
    iret

global not_implemented_irq
extern not_implemented_irq_handler
not_implemented_irq:
    pushad
    cld
    push ESP
    call not_implemented_irq_handler
    add esp, 4
    popad
    iret

global not_implemented_interrupt
extern not_implemented_interrupt_handler
not_implemented_interrupt:
    pushad
    cld
    push esp
    call not_implemented_interrupt_handler
    add esp, 4
    popad
    iret

global irq0_interrupt
extern irq0_handler
irq0_interrupt:
    pushad
    cld
    call irq0_handler
    popad
    iret

global irq1_interrupt
extern irq1_handler
irq1_interrupt:
    pushad
    cld
    call irq1_handler
    popad
    iret

global irq7_interrupt
extern irq7_handler
irq7_interrupt:
    pushad
    cld
    call irq7_handler
    popad
    iret

global irq15_interrupt
extern irq15_handler
irq15_interrupt:
    pushad
    cld
    call irq15_handler
    popad
    iret

global divide_by_zero_exception
extern divide_by_zero_handler
divide_by_zero_exception:
    pushad
    cld
    call divide_by_zero_handler
    popad
    iret
