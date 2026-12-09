/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004344ac reviewed_launcher_004344ac
 * Signature and identifiers may be inferred. Body: 004344ac-004344f7
 * Decompiler message: 
 */

void reviewed_launcher_004344ac(int *param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  byte extraout_DL;
  
  piVar2 = FUN_004031a4(param_1,param_2);
  if (piVar2[0xc] != 0) {
    iVar1 = piVar2[5];
    *(int *)(iVar1 + 0x28) = piVar2[0xc];
    *(int *)(iVar1 + 0x2c) = piVar2[0xd];
  }
  FUN_004354d0((int)piVar2,(int *)piVar2[0x19],extraout_ECX);
  FUN_00402e44((int *)piVar2[4]);
  FUN_00402e34(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar2);
  }
  return;
}

