/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001050 thunk_FUN_100016d0
 * Signature and identifiers may be inferred. Body: 10001050-10001054
 * Decompiler message: 
 */

undefined4 __cdecl thunk_FUN_100016d0(int param_1)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int **ppiVar7;
  undefined4 *puVar8;
  int *apiStack_e8 [5];
  int iStack_d4;
  int *piStack_d0;
  int *piStack_cc;
  undefined4 uStack_c8;
  int **ppiStack_c4;
  undefined4 uStack_c0;
  int *piStack_bc;
  undefined1 *puStack_b8;
  undefined4 *puStack_b4;
  undefined4 uStack_b0;
  int *piStack_ac;
  undefined4 uStack_a8;
  undefined4 auStack_6c [2];
  undefined4 uStack_64;
  uint uStack_30;
  
  iVar5 = DAT_10025cbc * 0x2fc4;
  if ((&DAT_10025ec0)[DAT_10025cbc * 0xbf1] == 0) {
    return 0;
  }
  iVar4 = param_1 * 0x50;
  DAT_10025d10 = *(int *)(&DAT_10025f14 + iVar5 + iVar4);
  uStack_a8 = 0x10001726;
  thunk_FUN_100013a0(DAT_10025cbc);
  if (DAT_100bed40 != (int *)0x0) {
    uStack_a8 = 0x10001738;
    (**(code **)(*DAT_100bed40 + 8))();
    DAT_100bed40 = (int *)0x0;
  }
  if (DAT_100bed3c != (int *)0x0) {
    uStack_a8 = 0x1000174d;
    (**(code **)(*DAT_100bed3c + 8))();
    DAT_100bed3c = (int *)0x0;
  }
  if (DAT_100bed44 != (int *)0x0) {
    uStack_a8 = 0x10001762;
    (**(code **)(*DAT_100bed44 + 8))();
    DAT_100bed44 = (int *)0x0;
  }
  if (DAT_10025d10 == 0) {
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100018e0;
    (**(code **)(*DAT_100bed34 + 0x50))();
    puStack_b8 = *(undefined1 **)(&DAT_10025ed8 + iVar5 + iVar4);
    uStack_b0 = 0;
    puStack_b4 = (undefined4 *)0x0;
    piStack_bc = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_c0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    ppiStack_c4 = (int **)DAT_100bed34;
    uStack_c8 = 0x10001905;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x54))();
    ppiVar7 = apiStack_e8;
    for (iVar3 = 0x1f; iVar3 != 0; iVar3 = iVar3 + -1) {
      *ppiVar7 = (int *)0x0;
      ppiVar7 = ppiVar7 + 1;
    }
    apiStack_e8[0] = (int *)0x7c;
    apiStack_e8[1] = (int *)0x21;
    DAT_100bed3c = (int *)0x0;
    while( true ) {
      if (DAT_10025d18 == 0) {
        puVar6 = (undefined4 *)(DAT_100de130 + 0xc);
        pcVar2 = thunk_FUN_10003470(iVar5);
        (*(code *)*puVar6)(s_Error_creating_flipping_chain_____1001ca6c,pcVar2);
      }
      iStack_d4 = DAT_10025d18;
      iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,apiStack_e8,&DAT_100bed3c,0);
      if (iVar5 == -0x7789fe84) goto LAB_10001a09;
      if (iVar5 == 0) break;
      DAT_10025d18 = DAT_10025d18 + -1;
    }
    auStack_6c[0] = 4;
    (**(code **)(*DAT_100bed3c + 0x30))(DAT_100bed3c,auStack_6c,&DAT_100bed40);
    piVar1 = DAT_100bed3c;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
    DAT_100bed54 = 1;
    thunk_FUN_10001d80();
  }
  else {
    DAT_10025cc0 = *(undefined4 *)(&DAT_10025ecc + iVar5 + iVar4);
    DAT_10025cc8 = *(int **)(&DAT_10025ed4 + iVar5 + iVar4);
    uStack_a8 = 0x10001798;
    thunk_FUN_100015a0(1);
    uStack_a8 = *(undefined4 *)(DAT_100de130 + 4);
    piStack_ac = DAT_100bed34;
    uStack_b0 = 0x100017b5;
    (**(code **)(*DAT_100bed34 + 0x50))();
    uStack_b0 = 0;
    puVar6 = (undefined4 *)&stack0xffffff68;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puStack_b8 = &stack0xffffff68;
    puStack_b4 = &DAT_100bed3c;
    piStack_bc = DAT_100bed34;
    uStack_c0 = 0x100017f5;
    uStack_30 = DAT_10025e0c | 0x200;
    (**(code **)(*DAT_100bed34 + 0x18))();
    ppiStack_c4 = &piStack_ac;
    uStack_c0 = 0;
    uStack_c8 = 0;
    piStack_cc = DAT_100bed34;
    piStack_d0 = (int *)0x10001809;
    (**(code **)(*DAT_100bed34 + 0x10))();
    piStack_d0 = *(int **)(DAT_100de130 + 4);
    iStack_d4 = 0;
    apiStack_e8[4] = piStack_bc;
    apiStack_e8[3] = (int *)0x1000181f;
    (**(code **)(*piStack_bc + 0x20))();
    apiStack_e8[3] = (int *)uStack_c8;
    apiStack_e8[2] = DAT_100bed3c;
    apiStack_e8[1] = (int *)0x1000182f;
    (**(code **)(*DAT_100bed3c + 0x70))();
    if (piStack_d0 != (int *)0x0) {
      apiStack_e8[1] = piStack_d0;
      apiStack_e8[0] = (int *)0x1000183d;
      (**(code **)(*piStack_d0 + 8))();
      piStack_d0 = (int *)0x0;
    }
    ppiStack_c4 = (int **)DAT_10025cc8;
    uStack_c0 = DAT_10025cc0;
    apiStack_e8[1] = (int *)0x0;
    uStack_c8 = 7;
    uStack_64 = 0x2040;
    apiStack_e8[0] = (int *)&DAT_100bed40;
    (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,&piStack_cc);
    piVar1 = DAT_100bed3c;
    DAT_100bed54 = 1;
    puVar6 = (undefined4 *)(&DAT_10025ecc + DAT_10025cbc * 0x2fc4 + iVar4);
    puVar8 = &DAT_10025cc0;
    for (iVar5 = 0x14; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    (**(code **)*piVar1)(piVar1,&DAT_100181b0,&DAT_100bed50);
  }
  iVar5 = thunk_FUN_10004b20();
  if (iVar5 != 0) {
    return 1;
  }
LAB_10001a09:
  thunk_FUN_10001470();
  return 0;
}

