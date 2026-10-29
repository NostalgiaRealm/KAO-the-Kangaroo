/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004345fc FUN_004345fc
 * Signature and identifiers may be inferred. Body: 004345fc-0043466f
 * Decompiler message: 
 */

void FUN_004345fc(int param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  byte bVar6;
  int local_1c [4];
  
  bVar6 = 0;
  piVar5 = local_1c;
  iVar1 = FUN_0043457c(param_1,param_2,(int)param_3);
  if (iVar1 == 0) {
    FUN_00402abc(param_3,0x10,0);
  }
  else {
    iVar2 = FUN_00433fcc(iVar1,'\x01');
    iVar3 = FUN_00433fcc(iVar1,'\x02');
    iVar4 = FUN_00433f60(iVar1,'\x01');
    iVar1 = FUN_00433f60(iVar1,'\x02');
    FUN_0040ee04(iVar1,iVar4,iVar3,piVar5,iVar2);
    piVar5 = local_1c;
    for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_3 = *piVar5;
      piVar5 = piVar5 + (uint)bVar6 * -2 + 1;
      param_3 = param_3 + (uint)bVar6 * -2 + 1;
    }
  }
  return;
}

