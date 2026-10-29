/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004391a8 FUN_004391a8
 * Signature and identifiers may be inferred. Body: 004391a8-00439218
 * Decompiler message: 
 */

void FUN_004391a8(int *param_1,int param_2)

{
  IStream *pIVar1;
  IStream *pstm;
  HIMAGELIST himl;
  BOOL BVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x4391bf;
  pIVar1 = (IStream *)FUN_00414d20((int *)&PTR_FUN_0040e984,'\x01',param_2,0);
  puStack_14 = &LAB_00439219;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  pstm = pIVar1;
  if (pIVar1 != (IStream *)0x0) {
    pstm = pIVar1 + 5;
  }
  himl = (HIMAGELIST)FUN_00437f30(param_1);
  BVar2 = ImageList_Write(himl,pstm);
  if (BVar2 == 0) {
    piVar3 = FUN_0040b130((int *)&DAT_0040deb0,'\x01',(undefined4 *)PTR_PTR_0047cb78);
    FUN_0040359c(piVar3);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_14 = (undefined1 *)0x439218;
  FUN_00402e44((int *)pIVar1);
  return;
}

