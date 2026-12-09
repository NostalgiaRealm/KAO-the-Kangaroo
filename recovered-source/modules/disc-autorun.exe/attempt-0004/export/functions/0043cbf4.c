/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043cbf4 reviewed_launcher_0043cbf4
 * Signature and identifiers may be inferred. Body: 0043cbf4-0043cc63
 * Decompiler message: 
 */

void reviewed_launcher_0043cbf4(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x2d) != '\0') {
    if (((*(short *)(param_1 + 0x82) != 0) && (iVar1 = FUN_0043c930(param_1), iVar1 != 0)) &&
       (iVar1 = FUN_0043c930(param_1), *(int *)(iVar1 + 0x30) != *(int *)(param_1 + 0x80))) {
      (**(code **)(param_1 + 0x80))(*(undefined4 *)(param_1 + 0x84),param_1);
      return;
    }
    if (((*(byte *)(param_1 + 0x20) & 0x10) == 0) && (*(int *)(param_1 + 0x38) != 0)) {
      (**(code **)(**(int **)(param_1 + 0x38) + 0x18))();
    }
    else if (*(short *)(param_1 + 0x82) != 0) {
      (**(code **)(param_1 + 0x80))(*(undefined4 *)(param_1 + 0x84),param_1);
    }
  }
  return;
}

