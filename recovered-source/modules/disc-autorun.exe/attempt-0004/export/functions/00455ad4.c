/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455ad4 reviewed_launcher_00455ad4
 * Signature and identifiers may be inferred. Body: 00455ad4-00455b31
 * Decompiler message: 
 */

void reviewed_launcher_00455ad4(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  byte extraout_DL;
  int iVar3;
  int iVar4;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  iVar3 = *(int *)(piVar1[0x90] + 8);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      iVar2 = FUN_0040f860((undefined4 *)piVar1[0x90],iVar4);
      *(undefined4 *)(iVar2 + 500) = 0;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  FUN_00402e44((int *)piVar1[0x90]);
  FUN_00454a3c(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

