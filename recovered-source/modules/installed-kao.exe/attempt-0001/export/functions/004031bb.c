/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031bb thunk_FUN_0044ba10
 * Signature and identifiers may be inferred. Body: 004031bb-004031bf
 * Decompiler message: 
 */

void thunk_FUN_0044ba10(undefined4 param_1)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  if (DAT_005581b4 != 0) {
    thunk_FUN_0045d300();
    thunk_FUN_0045a360();
    thunk_FUN_004ae670();
    thunk_FUN_004a5590();
    uVar3 = 0;
    if (DAT_005581bc != 0) {
      puVar2 = &DAT_00557c90;
      do {
        thunk_FUN_0049a740(*puVar2,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
        uVar1 = DAT_005581bc;
        *puVar2 = 0;
        uVar3 = uVar3 + 1;
        puVar2 = puVar2 + 1;
      } while (uVar3 < uVar1);
    }
    uVar3 = 0;
    DAT_005581bc = 0;
    if (DAT_005581c0 != 0) {
      puVar2 = &DAT_00557760;
      do {
        thunk_FUN_0049a740(*puVar2,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
        uVar1 = DAT_005581c0;
        *puVar2 = 0;
        uVar3 = uVar3 + 1;
        puVar2 = puVar2 + 1;
      } while (uVar3 < uVar1);
    }
    DAT_005581c0 = 0;
    thunk_FUN_00451940();
    thunk_FUN_004517c0();
    thunk_FUN_00418fe0();
    thunk_FUN_0041be30();
    thunk_FUN_0049ba70();
    thunk_FUN_0049a6b0(param_1);
    thunk_FUN_004a5740();
    thunk_FUN_004995c0();
    DAT_005581b4 = 0;
    thunk_FUN_0049e530();
    thunk_FUN_0044e010();
  }
  return;
}

