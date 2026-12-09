/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10013053 FUN_10013053
 * Signature and identifiers may be inferred. Body: 10013053-1001307d
 * Decompiler message: 
 */

uint * __cdecl FUN_10013053(uint *param_1)

{
  size_t sVar1;
  uint *puVar2;
  
  if (param_1 != (uint *)0x0) {
    sVar1 = _strlen((char *)param_1);
    puVar2 = _malloc(sVar1 + 1);
    if (puVar2 != (uint *)0x0) {
      puVar2 = FUN_1000b680(puVar2,param_1);
      return puVar2;
    }
  }
  return (uint *)0x0;
}

