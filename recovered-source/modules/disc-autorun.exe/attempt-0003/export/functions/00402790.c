/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402790 FUN_00402790
 * Signature and identifiers may be inferred. Body: 00402790-004027b8
 * Decompiler message: 
 */

void FUN_00402790(uint param_1)

{
  uint uVar1;
  undefined4 uVar2;
  LPVOID pvVar3;
  undefined4 in_stack_00000000;
  
  uVar1 = param_1 & 0x7f;
  if (DAT_0047d004 != (code *)0x0) {
    uVar1 = (*DAT_0047d004)(uVar1,in_stack_00000000);
  }
  uVar2 = CONCAT31((int3)(uVar1 - 1 >> 8),*(undefined1 *)(uVar1 + 0x4027b8));
  if ((int)(uVar1 - 1) < 0) {
    pvVar3 = FUN_004062d0();
    uVar2 = *(undefined4 *)((int)pvVar3 + 4);
  }
  FUN_00403ac0(uVar2);
  return;
}

