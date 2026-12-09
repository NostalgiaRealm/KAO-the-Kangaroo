/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b7fc FUN_0042b7fc
 * Signature and identifiers may be inferred. Body: 0042b7fc-0042b88c
 * Decompiler message: 
 */

void FUN_0042b7fc(int *param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint uVar3;
  
  *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) | 8;
  piVar1 = (int *)param_2[0xb];
  uVar2 = FUN_00402fbc(piVar1,(int)&LAB_00428794);
  uVar3 = extraout_ECX;
  if ((char)uVar2 != '\0') {
    (**(code **)(*param_1 + 0x60))(param_1,piVar1);
    uVar3 = extraout_ECX_00;
  }
  FUN_00414740(param_1,param_2,uVar3);
  *(ushort *)(param_1 + 0x11) = *(ushort *)(param_1 + 0x11) & 0xfff7;
  if (param_1[9] != 0) {
    FUN_0042d260((int)param_1,0xb009,0,0);
    FUN_0042d260((int)param_1,0xb008,0,0);
    FUN_0042d260((int)param_1,0xb023,0,0);
    FUN_0042d260((int)param_1,0xb035,0,0);
    FUN_0042d260((int)param_1,0xb03d,0,0);
  }
  return;
}

