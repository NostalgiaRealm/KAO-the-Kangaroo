/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a37 thunk_FUN_0043b820
 * Signature and identifiers may be inferred. Body: 00401a37-00401a3b
 * Decompiler message: 
 */

void thunk_FUN_0043b820(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_0053eb7c != 0) {
    puVar1 = &DAT_00528cd8;
    do {
      thunk_FUN_00415940(puVar1);
      thunk_FUN_0045aa70(puVar1 + 0xc0);
      uVar3 = uVar3 + 1;
      puVar1 = puVar1 + 0xf4;
    } while (uVar3 < DAT_0053eb7c);
  }
  uVar3 = 0;
  if (DAT_0053eb78 != 0) {
    puVar2 = &DAT_0052b36c;
    do {
      if (*(char *)(puVar2 + -0x1d) == '\0') {
        thunk_FUN_0049a740(puVar2[-1],0x85,s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
        thunk_FUN_0049a740(*puVar2,0x86,s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
        thunk_FUN_0049a740(puVar2[1],0x87,s_C__Tate_Tatuator_denis_asrc_enem_004d0b5c);
        thunk_FUN_0045b050(puVar2 + 0x2e);
        *(undefined1 *)(puVar2 + -0x1d) = 1;
        if (puVar2[0x2a] != 0) {
          thunk_FUN_00499eb0(puVar2[0x2d]);
          puVar2[0x2d] = 0xffffffff;
        }
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 100;
    } while (uVar3 < DAT_0053eb78);
  }
  DAT_0053eb7c = 0;
  DAT_0053eb78 = 0;
  return;
}

