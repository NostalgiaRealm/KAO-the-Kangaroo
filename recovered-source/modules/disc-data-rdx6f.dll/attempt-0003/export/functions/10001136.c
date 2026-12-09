/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001136 thunk_FUN_10005ce0
 * Signature and identifiers may be inferred. Body: 10001136-1000113a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10005ce0(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  int *piVar6;
  undefined4 *puVar7;
  uint *puVar8;
  int aiStack_64 [24];
  int iStack_4;
  
  aiStack_64[10] = 1;
  aiStack_64[0xb] = 1;
  aiStack_64[0xc] = 2;
  aiStack_64[0xd] = 2;
  aiStack_64[7] = 0;
  aiStack_64[8] = 0;
  aiStack_64[9] = 0;
  aiStack_64[0] = 0x20;
  aiStack_64[1] = 0x10;
  aiStack_64[2] = 8;
  aiStack_64[3] = 0x20;
  aiStack_64[4] = 0x10;
  aiStack_64[5] = 0x20;
  aiStack_64[6] = 0x10;
  uVar3 = 0;
  do {
    iVar2 = *(int *)((int)aiStack_64 + uVar3 + 0x1c);
    piVar5 = aiStack_64 + 0xe;
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *piVar5 = 0;
      piVar5 = piVar5 + 1;
    }
    aiStack_64[0xf] = *(undefined4 *)((int)aiStack_64 + uVar3);
    iStack_4 = 0;
    aiStack_64[0xe] = iVar2;
    (**(code **)(*DAT_100bed48 + 0x20))
              (DAT_100bed48,explicit_callback_body_10005ee0,aiStack_64 + 0xe);
    if (iStack_4 != 0) {
      piVar5 = aiStack_64 + 0x10;
      piVar6 = &DAT_10025d34 + iVar2 * 8;
      for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
        *piVar6 = *piVar5;
        piVar5 = piVar5 + 1;
        piVar6 = piVar6 + 1;
      }
      (&DAT_10025d94)[iVar2] = 1;
      (&DAT_10025d38)[iVar2 * 8] = (&DAT_10025d38)[iVar2 * 8] & 0xfff18163;
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0x1c);
  if ((DAT_10025d94 == 0) || (DAT_10025d9c == 0)) {
    (**(code **)(DAT_100de130 + 0xc))(s_Couldn_t_find_all_needed_texture_1001e55c);
  }
  if (DAT_10025d98 == 0) {
    _DAT_10025d28 = 1;
    DAT_10025d98 = 1;
    puVar4 = &DAT_10025d34;
    puVar7 = &DAT_10025d54;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar7 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar7 = puVar7 + 1;
    }
  }
  puVar8 = &DAT_10025d44;
  piVar5 = (int *)&DAT_10025db4;
  do {
    piVar5[-5] = puVar8[-1];
    thunk_FUN_10003320(*puVar8,piVar5 + -4,piVar5);
    thunk_FUN_10003320(puVar8[1],piVar5 + -3,piVar5 + 1);
    thunk_FUN_10003320(puVar8[2],piVar5 + -2,piVar5 + 2);
    thunk_FUN_10003320(puVar8[3],piVar5 + -1,piVar5 + 3);
    piVar5 = piVar5 + 9;
    puVar8 = puVar8 + 8;
  } while (piVar5 < &DAT_10025e20);
  return;
}

