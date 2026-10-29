/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042e51c FUN_0042e51c
 * Signature and identifiers may be inferred. Body: 0042e51c-0042e5ec
 * Decompiler message: 
 */

void FUN_0042e51c(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  byte extraout_DL;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00414584((int)piVar1);
  if ((char)piVar1[0x51] != '\0') {
    *(undefined1 *)(piVar1 + 0x51) = 0;
    FUN_0042a1d0((int)piVar1,'\0',extraout_ECX);
  }
  FUN_004054b4(piVar1 + 0x52);
  FUN_00402e44((int *)piVar1[0x50]);
  if (piVar1[9] != 0) {
    FUN_0042f0bc(piVar1,'\x01');
  }
  if (piVar1[0x53] != 0) {
    (**(code **)(*piVar1 + 0x9c))();
  }
  iVar2 = FUN_0042f2fc((int)piVar1);
  while (iVar2 != 0) {
    piVar3 = (int *)FUN_0042f2c0((int)piVar1,iVar2 + -1);
    FUN_0042f128((int)piVar1,piVar3);
    (**(code **)(*piVar3 + -4))(piVar3,1);
    iVar2 = FUN_0042f2fc((int)piVar1);
  }
  FUN_00402e44((int *)piVar1[0x4c]);
  if (piVar1[0x57] != 0) {
    FUN_00441c78(piVar1[0x57]);
  }
  FUN_0042b590(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

