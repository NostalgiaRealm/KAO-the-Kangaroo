/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a3ec FUN_0041a3ec
 * Signature and identifiers may be inferred. Body: 0041a3ec-0041a425
 * Decompiler message: 
 */

void FUN_0041a3ec(undefined4 param_1,int *param_2)

{
  bool bVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar3 = &LAB_0041a1fc;
  puVar2 = &LAB_0041a314;
  uVar4 = param_1;
  bVar1 = FUN_0041a370();
  (**(code **)(*param_2 + 8))(param_2,&DAT_0041a430,bVar1,puVar2,param_1,puVar3,uVar4);
  return;
}

