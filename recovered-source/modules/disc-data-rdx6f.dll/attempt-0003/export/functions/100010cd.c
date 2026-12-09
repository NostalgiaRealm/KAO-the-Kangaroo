/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100010cd thunk_FUN_10004b20
 * Signature and identifiers may be inferred. Body: 100010cd-100010d1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_10004b20(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 *puVar5;
  int *piStack_b4;
  int iStack_a0;
  int aiStack_9c [4];
  int aiStack_8c [18];
  undefined4 auStack_44 [8];
  uint uStack_24;
  
  piStack_b4 = aiStack_9c;
  puVar3 = &DAT_100de144;
  for (iVar2 = 0x13; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0xffffffff;
    puVar3 = puVar3 + 1;
  }
  puVar3 = &DAT_10031d30;
  for (iVar2 = 0x23400; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  piVar4 = aiStack_9c;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  DAT_100de178 = 0;
  DAT_100de17c = 0;
  DAT_100de170 = 0;
  DAT_100de174 = 0;
  DAT_100de15c = 0;
  _DAT_100de18c = 1;
  (**(code **)(*DAT_100bed38 + 0x28))(DAT_100bed38,&DAT_10025ca8,thunk_FUN_100033e0);
  if (iStack_a0 == 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_rdx6__No_DepthBuffer__1001e4b4);
  }
  DAT_10025e10 = (uint)(aiStack_9c[0] != 0);
  DAT_10025d1c = iStack_a0 - aiStack_9c[0];
  piVar4 = aiStack_8c;
  for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *piVar4 = 0;
    piVar4 = piVar4 + 1;
  }
  aiStack_8c[0] = 0x7c;
  aiStack_8c[1] = 0x1007;
  uStack_24 = DAT_10025e0c | 0x20000;
  puVar3 = (undefined4 *)&stack0xffffff54;
  puVar5 = auStack_44;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  }
  aiStack_8c[3] = DAT_10025cc0;
  aiStack_8c[2] = DAT_10025cc8;
  thunk_FUN_10002150(&PTR_caseD_8876081c_10004000,&stack0xffffff50,&piStack_b4);
  if (*(int *)(&DAT_10028dc0 + DAT_10025cbc * 0x2fc4) != 0) {
    piStack_b4 = (int *)((int)piStack_b4 - *(int *)(&DAT_10028dbc + DAT_10025cbc * 0x2fc4));
  }
  if (piStack_b4 < (int *)(DAT_10025cc8 * DAT_10025cc0 * 2)) {
    return 0;
  }
  iVar2 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,aiStack_8c,&DAT_100bed44,0);
  if (iVar2 == -0x7789fe84) {
    return 0;
  }
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_ZBuffer_Creation_error___s_1001e494,pcVar1);
  }
  (**(code **)(*DAT_100bed40 + 0xc))(DAT_100bed40,DAT_100bed44);
  iVar2 = (**(code **)(*DAT_100bed38 + 0x20))
                    (DAT_100bed38,&DAT_10025ca8,DAT_100bed40,&DAT_100bed48,0);
  if (iVar2 < 0) {
    puVar3 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar1 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar3)(s_Create3DDevice_Error___s_1001e474,pcVar1);
  }
  thunk_FUN_10005ce0();
  thunk_FUN_10003190();
  thunk_FUN_10004dd0();
  thunk_FUN_10005500();
  return 1;
}

