/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402036 thunk_FUN_00460b50
 * Signature and identifiers may be inferred. Body: 00402036-0040203a
 * Decompiler message: 
 */

void thunk_FUN_00460b50(void)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  
  if (DAT_0055b07c != 0) {
    if (DAT_004daae4 != -1) {
      DAT_004daae4 = -1;
    }
    if (DAT_005660b0 != -1) {
      DAT_005660b0 = -1;
    }
    iVar4 = 0;
    if (0 < DAT_00566248) {
      puVar2 = &DAT_00566c80;
      do {
        thunk_FUN_0049a740(*puVar2,0x6fb,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
        *puVar2 = 0;
        thunk_FUN_0049a740(puVar2[1],0x6fc,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
        iVar1 = DAT_00566248;
        puVar2[1] = 0;
        iVar4 = iVar4 + 1;
        puVar2 = puVar2 + 3;
      } while (iVar4 < iVar1);
    }
    iVar4 = 0;
    DAT_00566248 = 0;
    if (0 < DAT_00565a68) {
      puVar2 = &DAT_00569c98;
      do {
        thunk_FUN_0049a740(*puVar2,0x703,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
        *puVar2 = 0;
        thunk_FUN_0049a740(puVar2[2],0x704,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
        iVar1 = DAT_00565a68;
        puVar2[2] = 0;
        iVar4 = iVar4 + 1;
        puVar2 = puVar2 + 0xf;
      } while (iVar4 < iVar1);
    }
    DAT_00565a68 = 0;
    thunk_FUN_00415940(&DAT_005660d0);
    thunk_FUN_0045aa70(&DAT_005661e0);
    thunk_FUN_0045b050(&DAT_00565a40);
    thunk_FUN_00415940(&DAT_00565968);
    thunk_FUN_0045aa70(&DAT_005661f8);
    thunk_FUN_0045b050(&DAT_00566a50);
    thunk_FUN_00415940(&DAT_00565c80);
    thunk_FUN_00415940(&DAT_00565ef8);
    thunk_FUN_00415940(&DAT_00566a80);
    iVar4 = 0;
    if (0 < DAT_00566a20) {
      piVar3 = &DAT_005668cc;
      do {
        if (*piVar3 != 0) {
          thunk_FUN_00415940(*piVar3);
          thunk_FUN_0049a740(*piVar3,0x71f,s_C__Tate_Tatuator_denis_asrc_nin__004daf78);
        }
        iVar4 = iVar4 + 1;
        piVar3 = piVar3 + 3;
      } while (iVar4 < DAT_00566a20);
    }
    DAT_004daad0 = DAT_004daad4;
    DAT_00578dd8 = 0;
    DAT_00578de0 = 0;
    DAT_00578d44 = 0;
  }
  return;
}

