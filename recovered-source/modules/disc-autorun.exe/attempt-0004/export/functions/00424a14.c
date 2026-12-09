/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424a14 FUN_00424a14
 * Signature and identifiers may be inferred. Body: 00424a14-00424aa1;00424aa9-00424aaf
 * Decompiler message: 
 */

void FUN_00424a14(int *param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x424a2b;
  iVar1 = (**(code **)(*param_1 + 0xbc))();
  puStack_1c = (undefined1 *)0x424a38;
  uVar2 = (**(code **)(*param_1 + 0xb8))();
  puStack_1c = (undefined1 *)0x424a45;
  FUN_00403bd0(param_2,(undefined4 *)0x0,uVar2);
  if (uVar2 != 0) {
    puStack_1c = (undefined1 *)0x424a50;
    iVar3 = FUN_0042c230((int)param_1);
    puStack_1c = (undefined1 *)0x424a56;
    piVar4 = FUN_0040890c(iVar3 + 1);
    puStack_20 = &LAB_00424aa2;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = &stack0xfffffffc;
    iVar3 = FUN_00408920((int)piVar4);
    FUN_0042c240((int)param_1,piVar4,iVar3);
    FUN_00402844((undefined4 *)((int)piVar4 + iVar1),(undefined4 *)*param_2,uVar2);
    *in_FS_OFFSET = uStack_24;
    puStack_1c = (undefined1 *)0x424aa9;
    puStack_20 = (undefined1 *)0x424aa1;
    FUN_00408958((int)piVar4);
    return;
  }
  return;
}

