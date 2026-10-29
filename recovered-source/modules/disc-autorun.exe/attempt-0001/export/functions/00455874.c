/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455874 FUN_00455874
 * Signature and identifiers may be inferred. Body: 00455874-00455906
 * Decompiler message: 
 */

void FUN_00455874(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int local_1c;
  undefined1 local_18;
  int local_14;
  undefined1 local_10;
  
  if (*(int *)(param_1 + 500) != 0) {
    iVar3 = *(int *)(*(int *)(*(int *)(param_1 + 500) + 0x240) + 8) + -1;
    if (iVar3 < param_2) {
      local_18 = 0;
      local_10 = 0;
      local_1c = param_2;
      local_14 = iVar3;
      uVar1 = FUN_0040b16c((int)&DAT_0040dfc0,'\x01',(undefined4 *)PTR_LAB_0047ca7c,1,&local_1c);
      FUN_0040359c(uVar1);
    }
    iVar3 = FUN_00455784(param_1);
    iVar2 = FUN_00455768(param_1);
    FUN_0040f954(*(int **)(*(int *)(param_1 + 500) + 0x240),iVar2,param_2);
    if (-1 < iVar3) {
      FUN_00455784(param_1);
      FUN_00456068(*(int *)(param_1 + 500),iVar3);
    }
  }
  return;
}

