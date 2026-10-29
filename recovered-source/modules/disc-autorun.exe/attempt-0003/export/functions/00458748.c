/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458748 reviewed_launcher_00458748
 * Signature and identifiers may be inferred. Body: 00458748-0045879f
 * Decompiler message: 
 */

void reviewed_launcher_00458748(int *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int aiStack_18 [2];
  int aiStack_10 [2];
  
  if (*(int *)PTR_DAT_0047cb34 < 5) {
    FUN_00406df4(*(undefined4 *)(param_2 + 8),aiStack_10);
    FUN_0042be34(param_1,aiStack_10,aiStack_18);
    uVar1 = FUN_00406e08((undefined2 *)aiStack_18);
    iVar2 = FUN_00432394(param_1);
    FUN_0042d260((int)param_1,0x7b,iVar2,uVar1);
  }
  reviewed_launcher_0042d9c8(param_1,param_2);
  return;
}

