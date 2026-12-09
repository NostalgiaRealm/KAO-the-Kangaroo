/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410298 reviewed_launcher_00410298
 * Signature and identifiers may be inferred. Body: 00410298-004102d1
 * Decompiler message: 
 */

void reviewed_launcher_00410298(undefined4 param_1,int *param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  
  puVar3 = &LAB_004109f0;
  puVar2 = &LAB_00410d44;
  uVar4 = param_1;
  bVar1 = FUN_00410240();
  (**(code **)(*param_2 + 4))(param_2,"Strings",bVar1,puVar2,param_1,puVar3,uVar4);
  return;
}

