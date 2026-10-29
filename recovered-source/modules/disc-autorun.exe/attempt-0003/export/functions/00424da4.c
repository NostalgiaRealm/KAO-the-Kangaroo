/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424da4 reviewed_launcher_00424da4
 * Signature and identifiers may be inferred. Body: 00424da4-00424dd8
 * Decompiler message: 
 */

void reviewed_launcher_00424da4(int param_1,UINT *param_2)

{
  BOOL BVar1;
  
  if ((*param_2 == 7) && (*(int *)PTR_DAT_0047cde0 == 1)) {
    BVar1 = IsWindow((HWND)param_2[1]);
    if (BVar1 == 0) {
      param_2[1] = 0;
    }
  }
  FUN_0042ff0c(param_1,param_2);
  return;
}

