; module=disc-data-rdx6f.dll sha256=26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
; 1000acbd FUN_1000acbd
1000acbd	55	PUSH EBP
1000acbe	8bec	MOV EBP,ESP
1000acc0	51	PUSH ECX
1000acc1	9bdd7dfc	FSTSW word ptr [EBP + -0x4]
1000acc5	ff75fc	PUSH dword ptr [EBP + -0x4]
1000acc8	e8a8010000	CALL 0x1000ae75
1000accd	59	POP ECX
1000acce	c9	LEAVE
1000accf	c3	RET
