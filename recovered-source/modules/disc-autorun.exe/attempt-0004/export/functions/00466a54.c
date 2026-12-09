/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466a54 FUN_00466a54
 * Signature and identifiers may be inferred. Body: 00466a54-00466a8c
 * Decompiler message: 
 */

void FUN_00466a54(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < param_2) {
    do {
      *param_1 = 1;
      param_1[1] = iVar1;
      param_1[5] = param_3;
      param_1[6] = param_6;
      iVar1 = iVar1 + 1;
      param_1[7] = param_5;
      param_1[8] = param_4;
      param_1 = param_1 + 9;
    } while (iVar1 < param_2);
  }
  return;
}

