/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a820 FUN_0041a820
 * Signature and identifiers may be inferred. Body: 0041a820-0041a88a
 * Decompiler message: 
 */

void FUN_0041a820(int *param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iStack_10;
  
  iStack_10 = param_3;
  (**(code **)(*param_2 + 4))(param_2,&iStack_10,4);
  if (iStack_10 < 5) {
    (**(code **)(*param_1 + 8))(param_1,0);
  }
  else {
    uVar1 = FUN_0041ace8(param_1,param_2);
    if ((char)uVar1 == '\0') {
      FUN_0041a95c((int)param_1,param_2,iStack_10 + -4);
    }
    else {
      FUN_0041a88c((int)param_1,param_2);
    }
  }
  iVar2 = (**(code **)(*param_1 + 0x24))();
  *(bool *)((int)param_1 + 0x1a) = iVar2 != 0;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

