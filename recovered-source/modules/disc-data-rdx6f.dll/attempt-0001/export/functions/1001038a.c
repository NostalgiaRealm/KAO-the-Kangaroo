/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1001038a FUN_1001038a
 * Signature and identifiers may be inferred. Body: 1001038a-100103a8
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001038a(short param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)&DAT_10021844;
  do {
    if (param_1 == *(short *)ppuVar1) {
      return 0;
    }
    ppuVar1 = (undefined **)((int)ppuVar1 + 2);
  } while (ppuVar1 < &PTR_s_america_10021858);
  return 1;
}

