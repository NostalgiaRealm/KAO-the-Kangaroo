// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402c07

uint thunk_FUN_00409730(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  uint uStack_8;
  
  iVar4 = DAT_004cd5b8 * -0x44bf19b2;
  iVar3 = __ftol();
  DAT_004cd5b8 = iVar4 + 7 + iVar3;
  switch(iVar3) {
  case 0:
    uVar1 = 0xff;
    uStack_8 = 0x80;
    uVar2 = 0x80;
    break;
  case 1:
    uVar2 = 0x80;
    uStack_8 = 0xff;
    uVar1 = 0x80;
    break;
  case 2:
    uStack_8 = 0x80;
    uVar1 = 0x80;
    uVar2 = 0xff;
    break;
  case 3:
    uStack_8 = 0xff;
    uVar1 = 0xff;
    uVar2 = 0x80;
    break;
  case 4:
    uVar2 = 0xff;
    uVar1 = 0xff;
    uStack_8 = 0x80;
    break;
  case 5:
    uVar2 = 0xff;
    uStack_8 = 0xff;
    uVar1 = 0x80;
    break;
  default:
    uStack_8 = 0x40;
    uVar2 = 0x80;
    uVar1 = 0xff;
  }
  return uStack_8 | (uint)CONCAT11(uVar1,uVar2) << 8;
}


