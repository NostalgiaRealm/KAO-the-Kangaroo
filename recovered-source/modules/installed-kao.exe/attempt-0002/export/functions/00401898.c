/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401898 thunk_FUN_0045cec0
 * Signature and identifiers may be inferred. Body: 00401898-0040189c
 * Decompiler message: 
 */

void thunk_FUN_0045cec0(void)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 *puVar6;
  int *piStack_8;
  uint uStack_4;
  
  DAT_00563d18 = 0;
  if (DAT_0055b2d0 != 0) {
    uStack_4 = 0;
    if (DAT_0055b2d0 != 0) {
      piStack_8 = &DAT_0055b2d8;
      do {
        uVar3 = 0;
        piVar2 = piStack_8;
        if (piStack_8[0x200] != 0) {
          do {
            iVar1 = *piVar2;
            thunk_FUN_00415940(iVar1 + 0x20);
            thunk_FUN_0049a740(iVar1,0xaa,s_C__Tate_Tatuator_denis_asrc_movi_004da9c8);
            uVar3 = uVar3 + 1;
            piVar2 = piVar2 + 1;
          } while (uVar3 < (uint)piStack_8[0x200]);
        }
        piStack_8[0x200] = 0;
        if (piStack_8 != &DAT_0055b2d8) {
          piVar2 = piStack_8 + 0x203;
          piVar5 = &DAT_00635728;
          for (iVar1 = 0x21; iVar1 != 0; iVar1 = iVar1 + -1) {
            *piVar5 = *piVar2;
            piVar2 = piVar2 + 1;
            piVar5 = piVar5 + 1;
          }
          thunk_FUN_00429eb0(piStack_8 + 0x224);
          thunk_FUN_00456ef0();
          thunk_FUN_00428710();
        }
        thunk_FUN_0049a740(piStack_8[0x201],0xb3,s_C__Tate_Tatuator_denis_asrc_movi_004da9c8);
        uStack_4 = uStack_4 + 1;
        piStack_8 = piStack_8 + 0x229;
      } while (uStack_4 < DAT_0055b2d0);
    }
    puVar4 = &DAT_0055bae4;
    puVar6 = &DAT_00635728;
    for (iVar1 = 0x21; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar6 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar6 = puVar6 + 1;
    }
    thunk_FUN_00429eb0(&DAT_0055bb68);
    DAT_0055b2d0 = 0;
  }
  return;
}

