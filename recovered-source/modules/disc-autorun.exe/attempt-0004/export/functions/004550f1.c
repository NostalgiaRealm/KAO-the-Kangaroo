/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004550f1 gap_routine_004550f1
 * Signature and identifiers may be inferred. Body: 004550f1-0045518f
 * Decompiler message: 
 */

void gap_routine_004550f1(int param_1,short param_2,undefined *param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  short extraout_DX;
  int *unaff_EBX;
  int unaff_EBP;
  int unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffffff4;
  int iVar3;
  undefined *puStack_4;
  
  pcVar1 = (char *)(unaff_EDI * 9 + 0x30);
  *pcVar1 = *pcVar1 + (char)((uint)param_1 >> 8);
  *(undefined ***)((int)in_FS_OFFSET + param_1) = &puStack_4;
  if (param_2 != (short)unaff_EBX[0x85]) {
    puStack_4 = param_3;
    if (param_2 < 0) {
      FUN_00402d90(*unaff_EBX,(byte *)(unaff_EBP + -0x107));
      *(int *)(unaff_EBP + -7) = unaff_EBP + -0x107;
      *(undefined1 *)(unaff_EBP + -3) = 4;
      iVar3 = unaff_EBP + -7;
      in_stack_fffffff4 = 0;
      FUN_0040545c((undefined4 *)PTR_PTR_0047cb40,(int *)(unaff_EBP + -0x10b));
      uVar2 = FUN_0040b0b0((int)&DAT_0040e188,'\x01',*(byte **)(unaff_EBP + -0x10b),
                           in_stack_fffffff4,iVar3);
      FUN_0040359c(uVar2);
      param_2 = extraout_DX;
    }
    iVar3 = unaff_EBX[0x85];
    *(short *)(unaff_EBX + 0x85) = param_2;
    if (((short)iVar3 == 0) || (param_2 == 0)) {
      FUN_0042f944((int)unaff_EBX);
    }
    else {
      FUN_004551dc(unaff_EBX);
    }
  }
  *in_FS_OFFSET = in_stack_fffffff4;
  puStack_4 = &UNK_00455197;
  FUN_00403ae8((int *)(unaff_EBP + -0x10b));
  return;
}

