; The compatibility area: 0x270000 bytes at the very start of the DLL, with the same layout as in the original image (RVA 0x1000-0x271000).
; Data.cpp fills it when the DLL loads. This is an .asm file only because the C++ compiler can't put an array into a code section:
; the linker sorts .text$00 before the rest of .text, so the area starts exactly at RVA 0x1000.
.386
.model flat
IMAGE SEGMENT ALIGN(4096) READ EXECUTE ALIAS(".text$00") 'CODE'
PUBLIC _samp_image
_samp_image DB 270000h DUP (0)
IMAGE ENDS
END
