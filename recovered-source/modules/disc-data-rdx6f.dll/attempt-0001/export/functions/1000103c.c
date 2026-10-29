/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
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

