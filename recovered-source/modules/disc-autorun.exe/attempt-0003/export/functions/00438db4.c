/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438db4 reviewed_launcher_00438db4
 * Signature and identifiers may be inferred. Body: 00438db4-00438df8
 * Decompiler message: 
 */

void reviewed_launcher_00438db4(int param_1,int *param_2)

{
  bool bVar1;
  code *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  
  FUN_0041465c(param_1,param_2);
  puVar3 = &LAB_00439120;
  pcVar2 = FUN_004391a8;
  iVar4 = param_1;
  bVar1 = FUN_00438d58();
  (**(code **)(*param_2 + 8))(param_2,"Bitmap",bVar1,pcVar2,param_1,puVar3,iVar4);
  return;
}

