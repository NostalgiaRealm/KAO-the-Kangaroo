/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000118b thunk_FUN_100065f0
 * Signature and identifiers may be inferred. Body: 1000118b-1000118f
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100065f0(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int iStack_80;
  int aiStack_7c [2];
  undefined4 uStack_74;
  undefined4 uStack_70;
  uint *puStack_6c;
  undefined4 auStack_34 [9];
  uint *puStack_10;
  int iStack_c;
  
  iVar3 = param_3 * 0x234;
  if (*(int *)(&DAT_10031d54 + iVar3) == 0) {
    thunk_FUN_10002030(aiStack_7c,0x1007,0x1800,0);
    uStack_70 = (&DAT_10031d48)[param_3 * 0x8d];
    puVar4 = &DAT_10025d34 + *(int *)(&DAT_10031d40 + iVar3) * 8;
    puVar5 = auStack_34;
    for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_74 = (&DAT_10031d4c)[param_3 * 0x8d];
    piVar7 = &iStack_80;
    piVar8 = (int *)0x0;
    iVar1 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,aiStack_7c);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_Temp_surface_for_proc_text_error_1001e6b0,pcVar2);
    }
    thunk_FUN_10002030((undefined4 *)&stack0xffffff74,0,0,0);
    piVar6 = (int *)0x0;
    iVar1 = (**(code **)(*piVar8 + 100))(piVar8,0,&stack0xffffff74,1);
    if (iVar1 != 0) {
      (**(code **)(DAT_100de130 + 0xc))(s_Could_not_lock_temp_surface_for_p_1001e67c);
    }
  }
  else {
    thunk_FUN_10002030(aiStack_7c,0,0,0);
    piVar6 = (int *)(&DAT_10031d30)[param_3 * 0x8d];
    piVar7 = aiStack_7c;
    iVar1 = (**(code **)(*piVar6 + 100))(piVar6,0,piVar7,1);
    if (iVar1 != 0) {
      puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar2 = thunk_FUN_10003470(iVar1);
      (*(code *)*puVar4)(s_During_direct_proc_text_updating_1001e6e0,pcVar2);
    }
  }
  puVar4 = &DAT_10031d30 + param_3 * 0x8d;
  thunk_FUN_100069b0(puStack_6c,puStack_10,iStack_c,(int)puVar4,iStack_80);
  if (*(int *)(&DAT_10031d54 + iVar3) != 0) {
    (**(code **)(*(int *)*puVar4 + 0x80))((int *)*puVar4,0);
    return;
  }
  (**(code **)(*piVar7 + 0x80))(piVar7,0);
  iVar3 = (**(code **)(*(int *)*puVar4 + 0x14))((int *)*puVar4,0,piVar6,0,0x1000000,0);
  if (iVar3 != 0) {
    puVar4 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar2 = thunk_FUN_10003470(iVar3);
    (*(code *)*puVar4)(s_Blit_Error___s_1001e668,pcVar2);
  }
  if (piVar6 != (int *)0x0) {
    (**(code **)(*piVar6 + 8))(piVar6);
  }
  return;
}

