/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466a90 FUN_00466a90
 * Signature and identifiers may be inferred. Body: 00466a90-00466ad8
 * Decompiler message: 
 */

int * FUN_00466a90(int *param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  
  if (param_2 < 5) {
    *param_1 = param_2;
    iVar2 = 0;
    piVar1 = param_1;
    if (0 < param_2) {
      do {
        piVar1 = piVar1 + 1;
        *piVar1 = iVar2;
        iVar2 = iVar2 + 1;
      } while (iVar2 < param_2);
    }
    param_1[6] = 0;
    param_1[5] = 0;
    param_1[7] = param_3;
    param_1[8] = param_4;
    piVar1 = param_1 + 9;
  }
  else {
    piVar1 = (int *)FUN_00466a54(param_1,param_2,0,param_4,param_3,0);
  }
  return piVar1;
}

