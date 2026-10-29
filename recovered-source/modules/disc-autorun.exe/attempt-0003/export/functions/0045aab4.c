/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045aab4 FUN_0045aab4
 * Signature and identifiers may be inferred. Body: 0045aab4-0045ab1d
 * Decompiler message: 
 */

int FUN_0045aab4(int *param_1,int param_2)

{
  int iVar1;
  
  if ((param_1[4] != 200) && (param_1[4] != 0xc9)) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  iVar1 = FUN_0045ab20(param_1);
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      iVar1 = 1;
    }
    else if (iVar1 == 2) {
      if (param_2 != 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0x32;
        (**(code **)*param_1)();
      }
      FUN_004661c0((int)param_1);
      iVar1 = 2;
    }
  }
  return iVar1;
}

