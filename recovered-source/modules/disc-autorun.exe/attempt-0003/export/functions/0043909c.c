/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043909c FUN_0043909c
 * Signature and identifiers may be inferred. Body: 0043909c-00439114
 * Decompiler message: 
 */

void FUN_0043909c(int *param_1,int param_2)

{
  IStream *pIVar1;
  IStream *pstm;
  HIMAGELIST p_Var2;
  int iVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x4390b3;
  pIVar1 = (IStream *)FUN_00414d20((int *)&PTR_FUN_0040e984,'\x01',param_2,0);
  puStack_14 = &LAB_00439115;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  pstm = pIVar1;
  if (pIVar1 != (IStream *)0x0) {
    pstm = pIVar1 + 5;
  }
  p_Var2 = ImageList_Read(pstm);
  FUN_00437ef4(param_1,p_Var2);
  iVar3 = FUN_00437f30(param_1);
  if (iVar3 == 0) {
    piVar4 = FUN_0040b130((int *)&DAT_0040de58,'\x01',(undefined4 *)PTR_PTR_0047cccc);
    FUN_0040359c(piVar4);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_14 = (undefined1 *)0x439114;
  FUN_00402e44((int *)pIVar1);
  return;
}

