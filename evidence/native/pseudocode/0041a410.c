// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041a410

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041a410(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_c;
  float local_8;
  undefined4 local_4;
  
  if (DAT_00523040 == 0) {
    return;
  }
  uVar4 = DAT_00557d3c - DAT_005231c8;
  if (0xfa < uVar4) {
    DAT_00523040 = 0;
    return;
  }
  if (uVar4 < 0x3e) {
    uVar3 = uVar4 * 0xff;
  }
  else {
    if (uVar4 < 0xbc) {
      uVar3 = 0xff;
      goto LAB_0041a485;
    }
    uVar3 = uVar4 * -0xff + 0xf906;
  }
  uVar3 = uVar3 / 0x3e;
LAB_0041a485:
  local_c = DAT_00523648;
  local_4 = DAT_00523650;
  local_8 = (float)((float10)uVar4 * (float10)_DAT_004c7400 +
                    (float10)(uVar4 * uVar4) * (float10)_DAT_004c7410 + (float10)DAT_0052364c);
  if (*(int *)(&DAT_00522e38 + DAT_00523370 * 0x18) == 1) {
    uVar3 = 0xff;
  }
  if ((DAT_00523370 == 0xc) && (uVar3 != 0xff)) {
    (*DAT_005ccda8)(0xf,1);
  }
  (*DAT_005ccda8)(1,uVar3 == 0xff);
  (*DAT_005ccda8)(5,-(uVar3 != 0xff) & 2);
  iVar1 = DAT_00523370;
  if (*(int *)(&DAT_00522e38 + DAT_00523370 * 0x18) == 0) {
    thunk_FUN_00419de0(&local_c,DAT_00523370,uVar3,0,0);
  }
  else if (*(int *)(&DAT_00522e38 + DAT_00523370 * 0x18) == 1) {
    uVar2 = thunk_FUN_00454550(*(undefined4 *)(&DAT_00522e44 + DAT_00523370 * 0x18),
                               DAT_00557d3c >> 2);
    thunk_FUN_004441e0(&local_c,0,0,*(undefined4 *)(&DAT_00522e3c + iVar1 * 0x18),
                       *(undefined4 *)(&DAT_00522e40 + iVar1 * 0x18),uVar2,uVar3 << 0x18 | 0xffffff)
    ;
  }
  (*DAT_005ccda8)(5,0);
  (*DAT_005ccda8)(1,1);
  if ((DAT_00523370 == 0xc) && (uVar3 != 0xff)) {
    (*DAT_005ccda8)(0xf,0);
  }
  return;
}


