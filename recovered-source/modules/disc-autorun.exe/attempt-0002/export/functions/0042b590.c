/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b590 FUN_0042b590
 * Signature and identifiers may be inferred. Body: 0042b590-0042b647
 * Decompiler message: 
 */

void FUN_0042b590(int *param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  byte extraout_DL;
  undefined4 auStack_18 [4];
  
  piVar2 = FUN_004031a4(param_1,param_2);
  FUN_00449350(*(int *)PTR_DAT_0047cc8c,(int)piVar2);
  iVar1 = piVar2[0x24];
  if ((iVar1 == 0) || ((*(byte *)(iVar1 + 0x20) & 8) != 0)) {
    (**(code **)(*piVar2 + 0x60))(piVar2,0);
  }
  else {
    FUN_0042d260(iVar1,0xb039,0,piVar2);
    (**(code **)(*piVar2 + 0x60))(piVar2,0);
    FUN_0042bcc4((int)piVar2,auStack_18);
    FUN_00403020(piVar2,0xffffffff,auStack_18);
    piVar2[0x24] = 0;
  }
  FUN_00402e44((int *)piVar2[0x17]);
  piVar2[0x17] = 0;
  FUN_00402e44((int *)piVar2[0x19]);
  FUN_00402e44((int *)piVar2[0x16]);
  FUN_00408958(piVar2[0x15]);
  FUN_00414320(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar2);
  }
  return;
}

