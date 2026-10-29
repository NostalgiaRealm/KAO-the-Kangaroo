/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424978 FUN_00424978
 * Signature and identifiers may be inferred. Body: 00424978-00424a01
 * Decompiler message: 
 */

void FUN_00424978(int *param_1,char *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_c;
  
  puStack_20 = (undefined1 *)0x424992;
  iVar1 = (**(code **)(*param_1 + 0xbc))();
  puStack_20 = (undefined1 *)0x42499e;
  local_c = (**(code **)(*param_1 + 0xb8))();
  puStack_20 = (undefined1 *)0x4249a8;
  iVar2 = FUN_0042c230((int)param_1);
  puStack_20 = (undefined1 *)0x4249ae;
  piVar3 = FUN_0040890c(iVar2 + 1);
  puStack_24 = &LAB_00424a02;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = &stack0xfffffffc;
  iVar2 = FUN_00408920((int)piVar3);
  FUN_0042c240((int)param_1,piVar3,iVar2);
  if (param_3 <= local_c) {
    local_c = param_3 + -1;
  }
  FUN_00408754(param_2,(char *)((int)piVar3 + iVar1),local_c);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00424a09;
  puStack_24 = (undefined1 *)0x424a01;
  FUN_00408958((int)piVar3);
  return;
}

