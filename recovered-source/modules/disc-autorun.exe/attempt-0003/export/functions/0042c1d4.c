/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c1d4 FUN_0042c1d4
 * Signature and identifiers may be inferred. Body: 0042c1d4-0042c217
 * Decompiler message: 
 */

void FUN_0042c1d4(int *param_1,uint param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (*(char *)((int)param_1 + 0x47) != (char)param_2) {
    FUN_00403020(param_1,param_2,param_3);
    *(char *)((int)param_1 + 0x47) = (char)param_2;
    FUN_0042d260((int)param_1,0xb00b,param_2 & 0xff,0);
    FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

