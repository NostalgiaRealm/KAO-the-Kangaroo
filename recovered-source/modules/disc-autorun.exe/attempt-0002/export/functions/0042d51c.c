/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042d51c FUN_0042d51c
 * Signature and identifiers may be inferred. Body: 0042d51c-0042d555
 * Decompiler message: 
 */

void FUN_0042d51c(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar3 = &LAB_0042d4cc;
  puVar2 = &LAB_0042d4e0;
  uVar4 = param_1;
  uVar1 = FUN_0042d4ec();
  (**(code **)(*param_2 + 4))(param_2,"IsControl",uVar1,puVar2,param_1,puVar3,uVar4);
  return;
}

