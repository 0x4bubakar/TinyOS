global inb
global outb

; inb - return a byte from a given I/O port
; stack     [esp + 4]:  address of I/O port
;           [esp    ]:  return address pushed by calling function
inb:
    mov dx, [esp + 4]   ; move address from I/O port to the dx register
    in  al, dx          ; read a byte from I/O port and store in al register
    ret                 ; return the read byte

; outb - sends a byte to an I/O port
; stack:    [esp + 8]: data byte value (in a 4-byte stack location)
;           [esp + 4]: I/O port address (in a 4-byte stack location)
;           [esp    ]: 4-byte return address pushed by calling the function
outb:
    mov al, [esp + 8]   ; move data to be sent in the al register
    mov dx, [esp + 4]   ; move address of the i/o port into the dx register
    out dx, al          ; send the data to the i/o port
    ret                 ; return to the calling function at esp