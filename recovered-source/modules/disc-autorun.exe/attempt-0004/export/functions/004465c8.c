/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004465c8 reviewed_launcher_004465c8
 * Signature and identifiers may be inferred. Body: 004465c8-00446651
 * Decompiler message: 
 */

void reviewed_launcher_004465c8(int *param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_EDX;
  int extraout_EDX_00;
  int iVar2;
  
  if (((*(uint *)(param_2 + 4) & 0xfff0) == 0xf020) && (param_1 == *(int **)(DAT_0047d7d0 + 0x38)))
  {
    func_0x0044964c(DAT_0047d7d0,param_2);
    param_3 = extraout_ECX;
    iVar2 = extraout_EDX;
  }
  else if (((*(uint *)(param_2 + 4) & 0xfff0) != 0xf010) ||
          ((((*(byte *)(param_1 + 8) & 0x10) != 0 || (*(char *)((int)param_1 + 0x4b) == '\0')) ||
           (iVar2 = param_2, *(char *)((int)param_1 + 0x213) == '\x01')))) {
    reviewed_launcher_00431568(param_1,param_2);
    param_3 = extraout_ECX_00;
    iVar2 = extraout_EDX_00;
  }
  uVar1 = *(uint *)(param_2 + 4) & 0xfff0;
  if (((uVar1 == 0xf020) || (uVar1 == 0xf120)) &&
     (((*(byte *)(param_1 + 8) & 0x10) == 0 && (*(char *)((int)param_1 + 0x4b) != '\0')))) {
    FUN_00403020(param_1,iVar2,param_3);
  }
  return;
}

