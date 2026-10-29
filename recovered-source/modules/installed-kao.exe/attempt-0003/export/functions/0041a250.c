/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0041a250 FUN_0041a250
 * Signature and identifiers may be inferred. Body: 0041a250-0041a3ac
 * Decompiler message: 
 */

void FUN_0041a250(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_c;
  float local_8;
  undefined4 local_4;
  
  if (DAT_00523658 == 0) {
    return;
  }
  uVar3 = DAT_00557d3c - DAT_005235f4;
  if (0x7d < uVar3) {
    DAT_00523658 = 0;
    return;
  }
  if (uVar3 < 0x1f) {
    uVar2 = uVar3 * 0xff;
  }
  else {
    if (uVar3 < 0x5e) {
      uVar2 = 0xff;
      goto LAB_0041a2bd;
    }
    uVar2 = uVar3 * -0xff + 0x7c83;
  }
  uVar2 = uVar2 / 0x1f;
LAB_0041a2bd:
  local_c = DAT_00522f70;
  local_4 = DAT_00522f78;
  local_8 = (float)((float10)uVar3 * (float10)0.3 + (float10)(uVar3 * uVar3) * (float10)0.002 +
                   (float10)DAT_00522f74);
  (*DAT_005ccda8)(5,-(uVar2 != 0xff) & 2);
  if (DAT_00522e68 == 0) {
    thunk_FUN_00419de0(&local_c,2,0xff,0,0);
  }
  else if (DAT_00522e68 == 1) {
    uVar1 = thunk_FUN_00454550(DAT_00522e74,DAT_00557d3c >> 2);
    thunk_FUN_004441e0(&local_c,0,0,DAT_00522e6c,DAT_00522e70,uVar1,0xffffffff);
    (*DAT_005ccda8)(5,0);
    return;
  }
  (*DAT_005ccda8)(5,0);
  return;
}

