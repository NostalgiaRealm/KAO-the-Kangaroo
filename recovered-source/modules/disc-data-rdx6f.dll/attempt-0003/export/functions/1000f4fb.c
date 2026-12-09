/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000f4fb locale_callback_entry_1000f4fb
 * Signature and identifiers may be inferred. Body: 1000f4fb-1000f6cf
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 locale_callback_entry_1000f4fb(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  
  uVar5 = (uint)DAT_100dedba;
  if (DAT_100ded70 == 0) {
    FUN_10007370(DAT_100ded88);
    FUN_10007370(DAT_100ded8c);
    FUN_10007370(DAT_100ded90);
    DAT_100ded88 = (undefined *)0x0;
    DAT_100ded8c = (undefined *)0x0;
    DAT_100ded90 = (char *)0x0;
    pvVar4 = _malloc(2);
    *(void **)PTR_PTR_10021c08 = pvVar4;
    if (*(uint **)PTR_PTR_10021c08 != (uint *)0x0) {
      FUN_1000b680(*(uint **)PTR_PTR_10021c08,(uint *)&DAT_10019dcc);
      pvVar4 = _malloc(2);
      *(void **)(PTR_PTR_10021c08 + 4) = pvVar4;
      if (*(undefined1 **)(PTR_PTR_10021c08 + 4) != (undefined1 *)0x0) {
        **(undefined1 **)(PTR_PTR_10021c08 + 4) = 0;
        pvVar4 = _malloc(2);
        *(void **)(PTR_PTR_10021c08 + 8) = pvVar4;
        if (*(undefined1 **)(PTR_PTR_10021c08 + 8) != (undefined1 *)0x0) {
          **(undefined1 **)(PTR_PTR_10021c08 + 8) = 0;
          DAT_10020a9c = **(undefined1 **)PTR_PTR_10021c08;
          _DAT_10020aa0 = 1;
          return 0;
        }
      }
    }
  }
  else {
    iVar1 = FUN_10011535(1,uVar5,0xe,(char *)&DAT_100ded88);
    iVar2 = FUN_10011535(1,uVar5,0xf,(char *)&DAT_100ded8c);
    iVar3 = FUN_10011535(1,uVar5,0x10,(char *)&DAT_100ded90);
    FUN_1000f6d0(DAT_100ded90);
    if ((iVar1 == 0 && iVar2 == 0) && iVar3 == 0) {
      if (*(undefined **)PTR_PTR_10021c08 != &DAT_10021bd0) {
        FUN_10007370(*(undefined **)PTR_PTR_10021c08);
        FUN_10007370(*(undefined **)(PTR_PTR_10021c08 + 4));
        FUN_10007370(*(undefined **)(PTR_PTR_10021c08 + 8));
      }
      *(undefined **)PTR_PTR_10021c08 = DAT_100ded88;
      *(undefined **)(PTR_PTR_10021c08 + 4) = DAT_100ded8c;
      *(char **)(PTR_PTR_10021c08 + 8) = DAT_100ded90;
      DAT_10020a9c = **(undefined1 **)PTR_PTR_10021c08;
      _DAT_10020aa0 = 1;
      return 0;
    }
    FUN_10007370(DAT_100ded88);
    FUN_10007370(DAT_100ded8c);
    FUN_10007370(DAT_100ded90);
    DAT_100ded88 = (undefined *)0x0;
    DAT_100ded8c = (undefined *)0x0;
    DAT_100ded90 = (char *)0x0;
  }
  return 0xffffffff;
}

