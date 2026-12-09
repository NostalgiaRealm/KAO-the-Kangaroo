/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438498 FUN_00438498
 * Signature and identifiers may be inferred. Body: 00438498-00438516
 * Decompiler message: 
 */

void FUN_00438498(int *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  HIMAGELIST himl;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_00438517;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar2 = FUN_0043824c(param_1);
  if (iVar2 <= param_2) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047caf8,(int *)&local_8);
    piVar3 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_8);
    FUN_0040359c(piVar3);
  }
  bVar1 = FUN_00437d5c((int)param_1);
  uVar4 = extraout_ECX;
  uVar5 = extraout_EDX;
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00437f30(param_1);
    ImageList_Remove(himl,param_2);
    uVar4 = extraout_ECX_00;
    uVar5 = extraout_EDX_00;
  }
  FUN_00403020(param_1,uVar5,uVar4);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0043851e;
  puStack_18 = (undefined1 *)0x438516;
  FUN_00403ae8((int *)&local_8);
  return;
}

