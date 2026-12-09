/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d4c thunk_FUN_0049e250
 * Signature and identifiers may be inferred. Body: 00402d4c-00402d50
 * Decompiler message: 
 */

void thunk_FUN_0049e250(void)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  
  puVar5 = &DAT_005ccf98;
  do {
    if ((puVar5[8] != 0) && (puVar5[2] != 0)) {
      if (DAT_005e3564 == 0) {
        iVar3 = (**(code **)(*(int *)*puVar5 + 0x30))
                          ((int *)*puVar5,0,0,(&DAT_005cd41c)[puVar5[6] * 0x16]);
        if (iVar3 != 0) {
          thunk_FUN_0042ec60(s_Cant_play_sbuffer___004df134);
        }
      }
      uVar1 = puVar5[4];
      if (DAT_005e3564 == 0) {
        if (DAT_005ccf80 == 0x2b11) {
          piVar2 = (int *)*puVar5;
          iVar3 = *piVar2;
          uVar4 = __ftol();
          (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
        }
        if (DAT_005ccf80 == 0x5622) {
          piVar2 = (int *)*puVar5;
          if (DAT_005e3564 == 0) {
            iVar3 = *piVar2;
            uVar4 = __ftol();
            (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
            goto LAB_0049e30c;
          }
        }
        else {
LAB_0049e30c:
          if ((DAT_005ccf80 == 0xac44) && (piVar2 = (int *)*puVar5, DAT_005e3564 == 0)) {
            iVar3 = *piVar2;
            uVar4 = __ftol();
            (**(code **)(iVar3 + 0x44))(piVar2,uVar4);
          }
        }
        puVar5[4] = uVar1;
      }
    }
    puVar5[8] = 0;
    puVar5 = puVar5 + 9;
    if (0x5cd417 < (int)puVar5) {
      return;
    }
  } while( true );
}

