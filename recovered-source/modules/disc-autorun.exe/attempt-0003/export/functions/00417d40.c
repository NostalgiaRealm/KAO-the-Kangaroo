/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417d40 FUN_00417d40
 * Signature and identifiers may be inferred. Body: 00417d40-00417d7c
 * Decompiler message: 
 */

void FUN_00417d40(int *param_1,undefined *param_2,LPSIZE param_3)

{
  int c;
  LPCSTR lpString;
  
  FUN_00417ff8(param_1,3);
  param_3->cx = 0;
  param_3->cy = 0;
  c = FUN_00403d68((int)param_2);
  lpString = FUN_00403f2c(param_2);
  GetTextExtentPoint32A((HDC)param_1[1],lpString,c,param_3);
  return;
}

