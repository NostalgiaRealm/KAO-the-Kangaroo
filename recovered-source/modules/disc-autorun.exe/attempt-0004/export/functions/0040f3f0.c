/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f3f0 FUN_0040f3f0
 * Signature and identifiers may be inferred. Body: 0040f3f0-0040f463;0040f46d-0040f472
 * Decompiler message: 
 */

void FUN_0040f3f0(undefined *param_1,HMODULE param_2,undefined4 *param_3)

{
  LPCSTR lpName;
  HRSRC pHVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar4;
  LPCSTR lpType;
  
  if (param_2 == (HMODULE)0x0) {
    param_2 = DAT_0047d4d8;
  }
  lpType = (LPCSTR)0xa;
  lpName = FUN_00403f2c(param_1);
  pHVar1 = FindResourceA(param_2,lpName,lpType);
  if (pHVar1 != (HRSRC)0x0) {
    piVar2 = FUN_004118c4((int *)&PTR_reviewed_launcher_004113d0_0040e804,'\x01',param_2,(LPCSTR)0xa
                          ,param_1);
    uVar4 = *in_FS_OFFSET;
    *in_FS_OFFSET = &stack0xffffffe0;
    uVar3 = FUN_004114f8((int)piVar2,(int *)*param_3);
    *param_3 = uVar3;
    *in_FS_OFFSET = uVar4;
    FUN_00402e44(piVar2);
    return;
  }
  return;
}

