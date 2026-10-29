/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100103fa FUN_100103fa
 * Signature and identifiers may be inferred. Body: 100103fa-10010418
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100103fa(short param_1)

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

