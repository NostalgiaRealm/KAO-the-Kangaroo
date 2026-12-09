/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029d7 thunk_FUN_0049dd90
 * Signature and identifiers may be inferred. Body: 004029d7-004029db
 * Decompiler message: 
 */

void __fastcall thunk_FUN_0049dd90(uint param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uStack_4;
  
  if (DAT_005e3564 == 0) {
    puVar2 = &DAT_005ccf98;
    uStack_4 = param_1;
    do {
      if ((puVar2[2] != 0) && (puVar2[8] == 0)) {
        if ((DAT_005e3564 == 0) &&
           (iVar1 = (**(code **)(*(int *)*puVar2 + 0x24))((int *)*puVar2,&uStack_4), iVar1 != 0)) {
          thunk_FUN_0042ec60(s_Cant_GetStatus_of_sound_buffer_004df2b4);
        }
        if (((uStack_4 & 1) == 0) && (DAT_005e3564 == 0)) {
          iVar1 = (**(code **)(*(int *)*puVar2 + 0x48))((int *)*puVar2);
          if (iVar1 != 0) {
            thunk_FUN_0042ec60(s_Cant_stop_sbuffer___004df1d8);
          }
          if ((DAT_005e3564 == 0) &&
             (iVar1 = (**(code **)(*(int *)*puVar2 + 8))((int *)*puVar2), iVar1 != 0)) {
            thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
          }
          puVar2[2] = 0;
          puVar2[1] = 0;
          puVar2[8] = 0;
          *(undefined4 *)puVar2[7] = 0;
        }
      }
      puVar2 = puVar2 + 9;
    } while ((int)puVar2 < 0x5cd418);
  }
  return;
}

