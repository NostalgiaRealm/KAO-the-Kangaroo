/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401613 thunk_FUN_00442c50
 * Signature and identifiers may be inferred. Body: 00401613-00401617
 * Decompiler message: 
 */

void thunk_FUN_00442c50(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  iVar2 = 0;
  if (0 < DAT_00546db8) {
    puVar3 = &DAT_00545db4;
    do {
      thunk_FUN_0049a740(*puVar3,0x9c0,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar2 < DAT_00546db8);
  }
  iVar2 = 0;
  DAT_00546db8 = 0;
  if (0 < DAT_0054c060) {
    puVar3 = &DAT_005435b0;
    do {
      thunk_FUN_0049a740(*puVar3,0x9c3,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar2 < DAT_0054c060);
  }
  iVar2 = 0;
  DAT_0054c060 = 0;
  if (0 < DAT_005495d8) {
    puVar3 = &DAT_005475c4;
    do {
      thunk_FUN_0049a740(puVar3[-1],0x9c6,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      thunk_FUN_0049a740(*puVar3,0x9c7,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar2 < DAT_005495d8);
  }
  DAT_005495d8 = 0;
  if (DAT_005495d4 != 0) {
    piVar4 = &DAT_005455b4;
    iVar2 = DAT_005495d4;
    do {
      iVar1 = *piVar4;
      if (*(int *)(iVar1 + 4) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 4),0x9b0,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      }
      if (*(int *)(iVar1 + 0xc) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 0xc),0x9b1,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      }
      if (*(int *)(iVar1 + 0x14) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 0x14),0x9b2,s_C__Tate_Tatuator_denis_asrc_even_004d22b8)
        ;
      }
      thunk_FUN_0049a740(iVar1,0x9b3,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      piVar4 = piVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (DAT_005495cc != 0) {
    piVar4 = &DAT_00546dbc;
    iVar2 = DAT_005495cc;
    do {
      iVar1 = *piVar4;
      if (*(int *)(iVar1 + 4) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 4),0x9b0,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      }
      if (*(int *)(iVar1 + 0xc) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 0xc),0x9b1,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      }
      if (*(int *)(iVar1 + 0x14) != 0) {
        thunk_FUN_0049a740(*(int *)(iVar1 + 0x14),0x9b2,s_C__Tate_Tatuator_denis_asrc_even_004d22b8)
        ;
      }
      thunk_FUN_0049a740(iVar1,0x9b3,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
      piVar4 = piVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if (DAT_0054c070 != 0) {
    FUN_004b40cc(DAT_0054c070);
    DAT_0054c070 = 0;
  }
  return;
}

