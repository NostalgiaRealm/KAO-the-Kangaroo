/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100083ed FUN_100083ed
 * Signature and identifiers may be inferred. Body: 100083ed-10008407
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100083ed(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_100deb6c != (code *)0x0) {
    iVar1 = (*DAT_100deb6c)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

