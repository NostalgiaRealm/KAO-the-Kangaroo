/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000d580 setSBCS
 * Signature and identifiers may be inferred. Body: 1000d580-1000d5ab
 * Decompiler message: 
 */

/* Library Function - Single Match
    _setSBCS
   
   Library: Visual Studio 1998 Release */

void __cdecl setSBCS(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10016d20;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_10016e30 = 0;
  DAT_10016e24 = 0;
  DAT_10016e28 = 0;
  DAT_10016e34 = 0;
  DAT_10016e38 = 0;
  return;
}

