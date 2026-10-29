/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100130c3 FUN_100130c3
 * Signature and identifiers may be inferred. Body: 100130c3-100130ed
 * Decompiler message: 
 */

uint * __cdecl FUN_100130c3(uint *param_1)

{
  size_t sVar1;
  uint *puVar2;
  
  if (param_1 != (uint *)0x0) {
    sVar1 = _strlen((char *)param_1);
    puVar2 = _malloc(sVar1 + 1);
    if (puVar2 != (uint *)0x0) {
      puVar2 = FUN_1000b6f0(puVar2,param_1);
      return puVar2;
    }
  }
  return (uint *)0x0;
}

