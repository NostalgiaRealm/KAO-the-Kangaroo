/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414320 FUN_00414320
 * Signature and identifiers may be inferred. Body: 00414320-004143a4
 * Decompiler message: 
 */

void FUN_00414320(int *param_1,char param_2)

{
  int *piVar1;
  int *piVar2;
  byte extraout_DL;
  int iVar3;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00414584((int)piVar1);
  if (piVar1[5] != 0) {
    iVar3 = *(int *)(piVar1[5] + 8) + -1;
    if (-1 < iVar3) {
      do {
        piVar2 = (int *)FUN_0040f860((undefined4 *)piVar1[5],iVar3);
        (**(code **)(*piVar2 + 0x10))(piVar2,piVar1,1);
        if (piVar1[5] == 0) break;
        iVar3 = iVar3 + -1;
      } while (iVar3 != -1);
    }
    FUN_00402e44((int *)piVar1[5]);
    piVar1[5] = 0;
  }
  FUN_0041452c(piVar1);
  if ((int *)piVar1[1] != (int *)0x0) {
    FUN_004144f4((int *)piVar1[1],(int)piVar1);
  }
  FUN_0040fe44(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

