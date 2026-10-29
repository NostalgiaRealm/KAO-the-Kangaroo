/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430008 FUN_00430008
 * Signature and identifiers may be inferred. Body: 00430008-0043003a
 * Decompiler message: 
 */

bool FUN_00430008(HWND param_1,int *param_2)

{
  HANDLE pvVar1;
  int iVar2;
  
  pvVar1 = FUN_004294d4(param_1);
  if (pvVar1 != (HANDLE)0x0) {
    iVar2 = FUN_0042d260((int)pvVar1,*param_2 + 0xbc00,param_2[1],param_2[2]);
    param_2[3] = iVar2;
  }
  return pvVar1 != (HANDLE)0x0;
}

