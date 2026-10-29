/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0046d2f0 FUN_0046d2f0
 * Signature and identifiers may be inferred. Body: 0046d2f0-0046d355
 * Decompiler message: 
 */

void FUN_0046d2f0(int *param_1,int param_2)

{
  undefined4 local_4;
  
  local_4 = DAT_00566080;
  thunk_FUN_00418140(&DAT_00578d24,0xc);
  thunk_FUN_00418140(&local_4,4);
  if (param_2 != 0) {
    DAT_00566080 = local_4;
  }
  thunk_FUN_00418140(&DAT_00578d1c,6);
  if (*param_1 == 1) {
    thunk_FUN_00460600();
  }
  thunk_FUN_00418140(&DAT_00578d64,4);
  return;
}

