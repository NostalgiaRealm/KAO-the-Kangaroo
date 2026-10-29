/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000f56b locale_callback_entry_1000f56b
 * Signature and identifiers may be inferred. Body: 1000f56b-1000f73f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 locale_callback_entry_1000f56b(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  
  uVar5 = (uint)DAT_100dedb2;
  if (DAT_100ded68 == 0) {
    FUN_100073e0(DAT_100ded80);
    FUN_100073e0(DAT_100ded84);
    FUN_100073e0(DAT_100ded88);
    DAT_100ded80 = (undefined *)0x0;
    DAT_100ded84 = (undefined *)0x0;
    DAT_100ded88 = (char *)0x0;
    pvVar4 = _malloc(2);
    *(void **)PTR_PTR_10021c08 = pvVar4;
    if (*(uint **)PTR_PTR_10021c08 != (uint *)0x0) {
      FUN_1000b6f0(*(uint **)PTR_PTR_10021c08,(uint *)&DAT_10019dcc);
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
    iVar1 = FUN_100115a5(1,uVar5,0xe,(char *)&DAT_100ded80);
    iVar2 = FUN_100115a5(1,uVar5,0xf,(char *)&DAT_100ded84);
    iVar3 = FUN_100115a5(1,uVar5,0x10,(char *)&DAT_100ded88);
    FUN_1000f740(DAT_100ded88);
    if ((iVar1 == 0 && iVar2 == 0) && iVar3 == 0) {
      if (*(undefined **)PTR_PTR_10021c08 != &DAT_10021bd0) {
        FUN_100073e0(*(undefined **)PTR_PTR_10021c08);
        FUN_100073e0(*(undefined **)(PTR_PTR_10021c08 + 4));
        FUN_100073e0(*(undefined **)(PTR_PTR_10021c08 + 8));
      }
      *(undefined **)PTR_PTR_10021c08 = DAT_100ded80;
      *(undefined **)(PTR_PTR_10021c08 + 4) = DAT_100ded84;
      *(char **)(PTR_PTR_10021c08 + 8) = DAT_100ded88;
      DAT_10020a9c = **(undefined1 **)PTR_PTR_10021c08;
      _DAT_10020aa0 = 1;
      return 0;
    }
    FUN_100073e0(DAT_100ded80);
    FUN_100073e0(DAT_100ded84);
    FUN_100073e0(DAT_100ded88);
    DAT_100ded80 = (undefined *)0x0;
    DAT_100ded84 = (undefined *)0x0;
    DAT_100ded88 = (char *)0x0;
  }
  return 0xffffffff;
}

