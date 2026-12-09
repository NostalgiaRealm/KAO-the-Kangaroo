/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041c914 FUN_0041c914
 * Signature and identifiers may be inferred. Body: 0041c914-0041c966
 * Decompiler message: 
 */

void FUN_0041c914(undefined4 param_1,HMODULE param_2,undefined *param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  
  uStackY_18 = 0x41c92c;
  piVar1 = FUN_004118c4((int *)&PTR_reviewed_launcher_004113d0_0040e804,'\x01',param_2,(LPCSTR)0x2,
                        param_3);
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  iVar2 = FUN_0041139c(piVar1);
  FUN_0041ca9c(param_1,piVar1,iVar2);
  *in_FS_OFFSET = uStackY_18;
  FUN_00402e44(piVar1);
  return;
}

