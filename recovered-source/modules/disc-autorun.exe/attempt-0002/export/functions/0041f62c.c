/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f62c FUN_0041f62c
 * Signature and identifiers may be inferred. Body: 0041f62c-0041f6b1
 * Decompiler message: 
 */

void FUN_0041f62c(int param_1)

{
  int iVar1;
  DOCINFOA local_18;
  
  FUN_0041f5bc(param_1,'\0');
  FUN_0041f490(param_1,'\x02');
  iVar1 = FUN_0041f99c(param_1);
  FUN_00417ba0(iVar1);
  iVar1 = FUN_0041f99c(param_1);
  FUN_0041f390(iVar1);
  *(undefined1 *)(param_1 + 0x1c) = 1;
  *(undefined1 *)(param_1 + 0x1d) = 0;
  *(undefined4 *)(param_1 + 0xc) = 1;
  FUN_00402abc(&local_18.cbSize,0x14,0);
  local_18.cbSize = 0x14;
  local_18.lpszDocName = FUN_00403f2c(*(undefined **)(param_1 + 0x18));
  SetAbortProc(*(HDC *)(param_1 + 0x20),FUN_0041f098);
  StartDocA(*(HDC *)(param_1 + 0x20),&local_18);
  StartPage(*(HDC *)(param_1 + 0x20));
  return;
}

