/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d6b thunk_FUN_004764e0
 * Signature and identifiers may be inferred. Body: 00401d6b-00401d6f
 * Decompiler message: 
 */

int thunk_FUN_004764e0(int param_1,undefined4 *param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 auStack_f8 [4];
  undefined4 uStack_e8;
  undefined4 auStack_e4 [21];
  code *pcStack_90;
  code *pcStack_8c;
  undefined4 uStack_88;
  char *pcStack_84;
  char *pcStack_80;
  char *pcStack_7c;
  undefined4 auStack_68 [26];
  
  DAT_005a95b0 = (undefined1)param_1;
  switch(param_1) {
  case 0:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476520;
    iVar4 = thunk_FUN_00479c10();
    break;
  case 1:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47653f;
    iVar4 = thunk_FUN_0047a8c0();
    break;
  default:
    pcStack_7c = s_Not_defined_Particle_Class_004ddf5c;
    pcStack_80 = (char *)0x476cd3;
    thunk_FUN_0042ec60();
    iVar4 = -1;
    break;
  case 3:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47655e;
    iVar4 = thunk_FUN_0047ae20();
    break;
  case 4:
    puVar3 = param_2;
    puVar5 = auStack_68;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    pcStack_7c = "j";
    iVar4 = thunk_FUN_00475990();
    pcStack_7c = (char *)0x0;
    pcStack_80 = (char *)0x0;
    pcStack_84 = (char *)0x0;
    uStack_88 = 8;
    pcStack_8c = thunk_FUN_0047b040;
    pcStack_90 = thunk_FUN_0047b1c0;
    puVar3 = auStack_68;
    puVar5 = auStack_f8;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    *(undefined4 *)(&DAT_0058d62c + iVar4 * 0xe0) = 100;
    *(undefined4 *)(&DAT_0058d638 + iVar4 * 0xe0) = 4;
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar4 * 0x38,8,1);
    uVar1 = thunk_FUN_00499e10();
    (&DAT_0058d640)[iVar4 * 0x38] = uVar1;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar4 * 0x38]);
    break;
  case 5:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476621;
    iVar4 = thunk_FUN_0047bb70();
    break;
  case 6:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476646;
    iVar4 = thunk_FUN_0047c020();
    break;
  case 7:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47666b;
    iVar4 = thunk_FUN_0047c640();
    break;
  case 8:
    puVar3 = param_2;
    puVar5 = auStack_68;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    pcStack_7c = "j";
    iVar4 = thunk_FUN_00475990();
    pcStack_7c = (char *)0x0;
    pcStack_80 = (char *)0x0;
    pcStack_84 = (char *)0x0;
    uStack_88 = 0x40;
    pcStack_8c = thunk_FUN_0047c800;
    pcStack_90 = thunk_FUN_0047c9c0;
    puVar3 = auStack_68;
    puVar5 = auStack_f8;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    thunk_FUN_004794d0(&DAT_0058d5a8 + iVar4 * 0x38,0x40,0x40);
    *(undefined4 *)(&DAT_0058d62c + iVar4 * 0xe0) = 0x19;
    thunk_FUN_00474cf0((&DAT_0058d610)[iVar4 * 0x38]);
    break;
  case 9:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476719;
    iVar4 = thunk_FUN_0047d260();
    break;
  case 10:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47673e;
    iVar4 = thunk_FUN_0047e300();
    break;
  case 0xb:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476788;
    iVar4 = thunk_FUN_0047ea50();
    break;
  case 0xc:
    iVar4 = 0;
    break;
  case 0xd:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4767ad;
    iVar4 = thunk_FUN_0047f400();
    break;
  case 0xe:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4767d3;
    iVar4 = thunk_FUN_0047fb00();
    break;
  case 0xf:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4767f2;
    iVar4 = thunk_FUN_00480110();
    break;
  case 0x10:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476811;
    iVar4 = thunk_FUN_004809e0();
    break;
  case 0x11:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476830;
    iVar4 = thunk_FUN_004811c0();
    break;
  case 0x12:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47684f;
    iVar4 = thunk_FUN_00481aa0();
    break;
  case 0x13:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47686e;
    iVar4 = thunk_FUN_00482060();
    break;
  case 0x15:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4768ac;
    iVar4 = thunk_FUN_00482860();
    break;
  case 0x16:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4768cb;
    iVar4 = thunk_FUN_004832b0();
    break;
  case 0x17:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4768ea;
    iVar4 = thunk_FUN_00483be0();
    break;
  case 0x18:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476763;
    iVar4 = thunk_FUN_00484330();
    break;
  case 0x19:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476909;
    iVar4 = thunk_FUN_00484820();
    break;
  case 0x1a:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47692e;
    iVar4 = thunk_FUN_00484e80();
    break;
  case 0x1b:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476953;
    iVar4 = thunk_FUN_004853e0();
    break;
  case 0x1c:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476978;
    iVar4 = thunk_FUN_004856c0();
    break;
  case 0x1d:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47699d;
    iVar4 = thunk_FUN_00485850();
    break;
  case 0x1e:
    pcStack_7c = (char *)0x0;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x47688d;
    iVar4 = thunk_FUN_00485d60();
    break;
  case 0x1f:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4769c2;
    iVar4 = thunk_FUN_00486720();
    break;
  case 0x20:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476a0c;
    iVar4 = thunk_FUN_00486b20();
    break;
  case 0x21:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476a31;
    iVar4 = thunk_FUN_00487870();
    break;
  case 0x22:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476a7b;
    iVar4 = thunk_FUN_00488c30();
    break;
  case 0x23:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476aa0;
    iVar4 = thunk_FUN_0048a850();
    break;
  case 0x24:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476a56;
    iVar4 = thunk_FUN_00489530();
    break;
  case 0x25:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476ac5;
    iVar4 = thunk_FUN_0048b550();
    break;
  case 0x26:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476aea;
    iVar4 = thunk_FUN_0048be00();
    break;
  case 0x27:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476b0f;
    iVar4 = thunk_FUN_0048bb40();
    break;
  case 0x28:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476b34;
    iVar4 = thunk_FUN_0048d500();
    break;
  case 0x29:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476b59;
    iVar4 = thunk_FUN_0048ddc0();
    break;
  case 0x2a:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476b7e;
    iVar4 = thunk_FUN_0048caa0();
    break;
  case 0x2b:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476bc8;
    iVar4 = thunk_FUN_0048e2d0();
    break;
  case 0x2c:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476ba3;
    iVar4 = thunk_FUN_0048e650();
    break;
  case 0x2d:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476bed;
    iVar4 = thunk_FUN_0048eb10();
    break;
  case 0x2e:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476c12;
    iVar4 = thunk_FUN_0048f060();
    break;
  case 0x2f:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x4769e7;
    iVar4 = thunk_FUN_0048f8d0();
    break;
  case 0x30:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476c37;
    iVar4 = thunk_FUN_0048fba0();
    break;
  case 0x31:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476c5c;
    iVar4 = thunk_FUN_004903a0();
    break;
  case 0x32:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476c7e;
    iVar4 = thunk_FUN_00490a80();
    break;
  case 0x33:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476ca0;
    iVar4 = thunk_FUN_00490f50();
    break;
  case 0x34:
    pcStack_7c = (char *)param_3;
    puVar3 = param_2;
    puVar5 = auStack_e4;
    for (iVar4 = 0x1a; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar5 = puVar5 + 1;
    }
    uStack_e8 = 0x476cc2;
    iVar4 = thunk_FUN_004914b0();
  }
  iVar2 = param_2[0xd];
  if ((param_4 != 0) && (-1 < iVar4)) {
    if (param_1 == 0xf) {
      pcStack_80 = s_clas_bonus_param1__d_004ddf98;
      pcStack_84 = (char *)0x0;
      uStack_88 = 0x476cff;
      pcStack_7c = (char *)iVar2;
      thunk_FUN_0040b1d0();
    }
    if (-1 < iVar4) {
      pcStack_7c = (char *)param_2;
      pcStack_84 = (char *)param_1;
      uStack_88 = 0x476d0e;
      pcStack_80 = (char *)iVar4;
      thunk_FUN_004380c0();
    }
  }
  pcStack_7c = (char *)param_2[0xd];
  if ((char *)iVar2 != pcStack_7c) {
    pcStack_84 = s_very_chujowy_bug__d__d_004ddf7c;
    uStack_88 = 0;
    pcStack_8c = (code *)0x476d26;
    pcStack_80 = (char *)iVar2;
    thunk_FUN_0040b1d0();
  }
  return iVar4;
}

