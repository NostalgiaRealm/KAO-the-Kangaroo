/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040ff60 reviewed_launcher_0040ff60
 * Signature and identifiers may be inferred. Body: 0040ff60-0040fff4
 * Decompiler message: 
 */

void reviewed_launcher_0040ff60(int *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *in_FS_OFFSET;
  int iStack_12c;
  int iStack_120;
  undefined *puStack_11c;
  undefined1 *puStack_118;
  byte abStack_108 [256];
  int iStack_8;
  
  puStack_118 = &stack0xfffffffc;
  iStack_8 = 0;
  puStack_11c = &UNK_0040fff5;
  iStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_120;
  FUN_00402d90(*param_1,abStack_108);
  FUN_00403d0c(param_2,abStack_108);
  iVar1 = FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  if (iVar1 != 0) {
    piVar2 = (int *)FUN_00403020(param_1,extraout_EDX_00,extraout_ECX_00);
    FUN_00403020(piVar2,&iStack_8,extraout_ECX_01);
    if (iStack_8 != 0) {
      iStack_12c = *param_2;
      FUN_00403e28(param_2,3);
    }
  }
  *in_FS_OFFSET = iStack_12c;
  FUN_00403ae8(&iStack_8);
  return;
}

