/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000103c thunk_FUN_10002030
 * Signature and identifiers may be inferred. Body: 1000103c-10001040
 * Decompiler message: 
 */

void __cdecl
thunk_FUN_10002030(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0x1f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[1] = param_2;
  *param_1 = 0x7c;
  param_1[0x1a] = param_3;
  param_1[0x1b] = param_4;
  return;
}

