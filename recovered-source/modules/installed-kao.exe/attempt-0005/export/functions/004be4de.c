/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be4de FUN_004be4de
 * Signature and identifiers may be inferred. Body: 004be4de-004be57a
 * Decompiler message: 
 */

uint FUN_004be4de(undefined4 param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  byte bVar4;
  
  bVar4 = 0;
  if ((param_2 & 8) != 0) {
    bVar4 = 0x20;
  }
  if ((param_2 & 0x4000) != 0) {
    bVar4 = bVar4 | 0x80;
  }
  if ((param_2 & 0x80) != 0) {
    bVar4 = bVar4 | 0x10;
  }
  uVar2 = param_1;
  iVar1 = CallDLL(param_1);
  if (iVar1 == 0) {
    uVar2 = CallDLL(uVar2);
    FUN_004bcb92(uVar2);
    uVar3 = 0xffffffff;
  }
  else {
    if (iVar1 == 2) {
      bVar4 = bVar4 | 0x40;
    }
    else if (iVar1 == 3) {
      bVar4 = bVar4 | 8;
    }
    uVar3 = FUN_004be31b();
    if (uVar3 == 0xffffffff) {
      DAT_00647bc0 = 0;
      DAT_00647bbc = 0x18;
      uVar3 = 0xffffffff;
    }
    else {
      FUN_004be3b0(uVar3,param_1);
      *(byte *)((&DAT_006494a0)[(int)uVar3 >> 5] + 4 + (uVar3 & 0x1f) * 8) = bVar4 | 1;
    }
  }
  return uVar3;
}

