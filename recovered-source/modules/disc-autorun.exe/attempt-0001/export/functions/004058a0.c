/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004058a0 FUN_004058a0
 * Signature and identifiers may be inferred. Body: 004058a0-00405912
 * Decompiler message: 
 */

char FUN_004058a0(undefined *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if (*(int *)(param_1 + 4) != 0xd7b1) {
    if (param_1 == &DAT_0047d04c) {
      FUN_00405a0f(&DAT_0047d04c);
      param_1 = &DAT_0047d04c;
      if (DAT_0047d050 == 0xd7b1) goto LAB_004058a9;
    }
    FUN_004027f4(0x68);
    return '\x1a';
  }
LAB_004058a9:
  uVar3 = *(uint *)(param_1 + 0xc);
  if (*(uint *)(param_1 + 0x10) <= uVar3) {
    iVar2 = (**(code **)(param_1 + 0x1c))();
    if (iVar2 != 0) {
      FUN_004027f4(iVar2);
      return '\x1a';
    }
    uVar3 = *(uint *)(param_1 + 0xc);
    if (*(uint *)(param_1 + 0x10) <= uVar3) {
      *(undefined1 *)(*(int *)(param_1 + 0x14) + uVar3) = 0x1a;
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
      return '\x1a';
    }
  }
  cVar1 = *(char *)(*(int *)(param_1 + 0x14) + uVar3);
  if (cVar1 != '\x1a') {
    *(uint *)(param_1 + 0xc) = uVar3 + 1;
  }
  return cVar1;
}

