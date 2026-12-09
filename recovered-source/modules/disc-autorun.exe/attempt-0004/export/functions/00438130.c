/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438130 FUN_00438130
 * Signature and identifiers may be inferred. Body: 00438130-004381f0;004381f8-0043822e
 * Decompiler message: 
 */

void FUN_00438130(int *param_1,int *param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  HBITMAP pHVar4;
  HBITMAP pHVar5;
  HIMAGELIST himl;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x43814b;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
  puStack_24 = &LAB_0043822f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if ((*(char *)((int)param_1 + 0x35) != '\0') && (param_3 != -1)) {
    puStack_20 = &stack0xfffffffc;
    piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX);
    uVar6 = *in_FS_OFFSET;
    *in_FS_OFFSET = &stack0xffffffcc;
    (**(code **)(*piVar2 + 8))(piVar2,param_2);
    FUN_0041d528(piVar2,param_3);
    FUN_00437d64(param_1);
    iVar3 = (**(code **)(*piVar2 + 100))();
    pHVar4 = (HBITMAP)FUN_00437f20((int)param_1,iVar3);
    pHVar5 = (HBITMAP)FUN_00437f40((int)param_1,param_2,piVar1);
    ImageList_Add((HIMAGELIST)param_1[0xc],pHVar5,pHVar4);
    *in_FS_OFFSET = uVar6;
    FUN_00402e44(piVar2);
    return;
  }
  pHVar5 = (HBITMAP)0x0;
  puStack_20 = &stack0xfffffffc;
  pHVar4 = (HBITMAP)FUN_00437f40((int)param_1,param_2,piVar1);
  himl = (HIMAGELIST)FUN_00437f30(param_1);
  ImageList_Add(himl,pHVar4,pHVar5);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00438236;
  puStack_24 = (undefined1 *)0x43822e;
  FUN_00402e44(piVar1);
  return;
}

