/* Auto-generated integer ML models (DT, RF, MLP) for XDP tail calls. */
#ifndef ESHIELD_ML_MODELS_H
#define ESHIELD_ML_MODELS_H

#define ESHIELD_DT_NFEAT 21

struct eshield_nn_scratch {
    __s64 f[21];
    __s64 x[21];
    __s64 h1[32];
    __s64 h2[16];
};

static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[19] <= 93500LL) {
        if (f[6] <= 268877968000LL) {
            if (f[1] <= 20500LL) {
                if (f[0] <= 20500LL) {
                    if (f[7] <= 246985812LL) {
                        if (f[0] <= 2500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[5] <= 1040000LL) {
                        if (f[1] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 1146500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    }
                }
            } else {
                if (f[18] <= 1088000LL) {
                    if (f[16] <= 73500LL) {
                        if (f[5] <= 72500LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[19] <= 90500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            if (f[7] <= 2572811438LL) {
                return 1;
            } else {
                if (f[18] <= 192500LL) {
                    return 1;
                } else {
                    if (f[6] <= 7337934848000LL) {
                        if (f[5] <= 6979000LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (f[18] <= 1024500LL) {
            if (f[17] <= 272500LL) {
                if (f[1] <= 1500LL) {
                    if (f[19] <= 240500LL) {
                        if (f[18] <= 164500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[5] <= 251500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[5] <= 248500LL) {
                        if (f[0] <= 101500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[18] <= 249500LL) {
                            return 0;
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[16] <= 350500LL) {
                    if (f[0] <= 201500LL) {
                        if (f[19] <= 349500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[10] <= 500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[17] <= 395500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[1] <= 110500LL) {
                            return 1;
                        } else {
                            return 1;
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    }
}

static __always_inline int eshield_rf_tree_0(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[1] <= 3500LL) {
                if (f[0] <= 20500LL) {
                    if (f[17] <= 169500LL) {
                        if (f[19] <= 8500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 130000LL) {
                                if (f[5] <= 154000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 147500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[18] <= 263500LL) {
                                if (f[0] <= 9000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                if (f[16] <= 294000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 76026LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (f[17] <= 79000LL) {
                    if (f[1] <= 10000LL) {
                        if (f[18] <= 15000LL) {
                            return 1;
                        } else {
                            if (f[5] <= 77500LL) {
                                if (f[19] <= 15500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[1] <= 13500LL) {
                        return 1;
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 26500LL) {
                                if (f[0] <= 3500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 1500LL) {
                if (f[0] <= 4000LL) {
                    if (f[19] <= 247500LL) {
                        if (f[18] <= 159500LL) {
                            if (f[19] <= 73500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[5] <= 305500LL) {
                        if (f[1] <= 500LL) {
                            if (f[18] <= 304000LL) {
                                if (f[17] <= 165000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 214500LL) {
                                if (f[5] <= 247000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 246500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 394500LL) {
                            return 1;
                        } else {
                            if (f[19] <= 396000LL) {
                                if (f[0] <= 75000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 813500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[0] <= 3500LL) {
                    if (f[18] <= 92500LL) {
                        if (f[1] <= 9000LL) {
                            if (f[17] <= 83500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 2500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 689500LL) {
                                return 1;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 500LL) {
                        if (f[1] <= 57500LL) {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 12500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 85000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[5] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[16] <= 730500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[19] <= 33500LL) {
                            if (f[17] <= 244500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 4500LL) {
                                if (f[5] <= 256500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 306500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[14] <= 969LL) {
            if (f[8] <= 42500LL) {
                if (f[6] <= 204802296000LL) {
                    if (f[2] <= 9500LL) {
                        if (f[5] <= 6973500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                if (f[10] <= 500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 2488930LL) {
                                if (f[0] <= 6000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 153920852LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[18] <= 42500LL) {
                            if (f[9] <= 71500LL) {
                                if (f[7] <= 15624LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[2] <= 78000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 6976500LL) {
                        return 0;
                    } else {
                        if (f[7] <= 189955094LL) {
                            if (f[6] <= 204860952000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 203000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 7337934848000LL) {
                                if (f[5] <= 6977500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    }
}


static __always_inline int eshield_rf_tree_1(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[20] <= 500LL) {
            if (f[2] <= 69000LL) {
                if (f[12] <= 1500LL) {
                    if (f[1] <= 500LL) {
                        if (f[18] <= 53500LL) {
                            if (f[9] <= 500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 49000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 305500LL) {
                                if (f[5] <= 304500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 814000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 92500LL) {
                            if (f[0] <= 20000LL) {
                                if (f[5] <= 87500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[16] <= 272500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[9] <= 3500LL) {
                        if (f[1] <= 4000LL) {
                            if (f[7] <= 0LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        } else {
            if (f[7] <= 201511LL) {
                if (f[17] <= 169500LL) {
                    if (f[16] <= 75550LL) {
                        if (f[18] <= 43500LL) {
                            if (f[9] <= 3500LL) {
                                if (f[7] <= 152981LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 112500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[12] <= 12500LL) {
                                return 0;
                            } else {
                                if (f[5] <= 798000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 102000LL) {
                            if (f[0] <= 14000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[5] <= 113500LL) {
                                if (f[16] <= 111500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[9] <= 1500LL) {
                        if (f[5] <= 521500LL) {
                            if (f[5] <= 519000LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[18] <= 667500LL) {
                                return 0;
                            } else {
                                if (f[16] <= 671000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 14188438LL) {
                            if (f[7] <= 28965LL) {
                                if (f[9] <= 3500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 6500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[17] <= 170500LL) {
                                if (f[7] <= 158578LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 218500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[17] <= 168500LL) {
                    if (f[17] <= 108500LL) {
                        if (f[12] <= 3500LL) {
                            if (f[0] <= 14000LL) {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[16] <= 58739LL) {
                            return 0;
                        } else {
                            if (f[16] <= 58830LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[18] <= 42500LL) {
                        if (f[3] <= 2500LL) {
                            if (f[7] <= 533843LL) {
                                if (f[5] <= 217500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[7] <= 335387LL) {
                                if (f[9] <= 4500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[5] <= 215500LL) {
                            if (f[6] <= 37479393LL) {
                                if (f[7] <= 344593LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[7] <= 381865LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[0] <= 14000LL) {
                                if (f[3] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[1] <= 2500LL) {
            if (f[16] <= 1218500LL) {
                if (f[0] <= 28500LL) {
                    return 1;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            if (f[8] <= 42500LL) {
                if (f[16] <= 1162417LL) {
                    if (f[9] <= 1500LL) {
                        if (f[19] <= 55500LL) {
                            return 0;
                        } else {
                            if (f[10] <= 2500LL) {
                                return 0;
                            } else {
                                if (f[6] <= 459399531LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 2500LL) {
                            if (f[17] <= 1294500LL) {
                                return 0;
                            } else {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[3] <= 26500LL) {
                                if (f[3] <= 7500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[3] <= 27500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[2] <= 5500LL) {
                        if (f[13] <= 417LL) {
                            if (f[0] <= 8500LL) {
                                if (f[16] <= 1356625LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[1] <= 4000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[10] <= 1500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 7337934848000LL) {
                            if (f[8] <= 1500LL) {
                                if (f[9] <= 5500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[8] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    }
}


static __always_inline int eshield_rf_tree_2(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[0] <= 20500LL) {
        if (f[3] <= 1500LL) {
            if (f[17] <= 1031500LL) {
                if (f[18] <= 127500LL) {
                    if (f[17] <= 112500LL) {
                        if (f[16] <= 88500LL) {
                            if (f[0] <= 9500LL) {
                                if (f[19] <= 26000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 92500LL) {
                                if (f[19] <= 91500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 23500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            return 1;
                        } else {
                            if (f[18] <= 119500LL) {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 3500LL) {
                        if (f[18] <= 869000LL) {
                            if (f[0] <= 7500LL) {
                                if (f[17] <= 242500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[20] <= 500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 1012500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[0] <= 8500LL) {
                            if (f[0] <= 6500LL) {
                                if (f[1] <= 23500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 728500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 19500LL) {
                                return 1;
                            } else {
                                if (f[17] <= 351000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[20] <= 500LL) {
                    return 0;
                } else {
                    if (f[0] <= 19500LL) {
                        if (f[13] <= 500LL) {
                            if (f[5] <= 1348000LL) {
                                return 0;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[0] <= 17500LL) {
                                if (f[0] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[19] <= 68500LL) {
                            return 0;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        } else {
            if (f[1] <= 2500LL) {
                if (f[16] <= 56000LL) {
                    return 0;
                } else {
                    return 1;
                }
            } else {
                if (f[6] <= 273415456000LL) {
                    if (f[5] <= 62026500LL) {
                        if (f[7] <= 149133758LL) {
                            if (f[12] <= 2500LL) {
                                if (f[6] <= 9300252LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[6] <= 115907LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[18] <= 208500LL) {
                                if (f[18] <= 203500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 20183LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[7] <= 2572578812LL) {
                        return 1;
                    } else {
                        if (f[3] <= 5000LL) {
                            return 0;
                        } else {
                            if (f[6] <= 7338983424000LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[18] <= 1024500LL) {
            if (f[10] <= 500LL) {
                if (f[5] <= 272500LL) {
                    if (f[17] <= 248500LL) {
                        if (f[19] <= 201500LL) {
                            if (f[19] <= 200500LL) {
                                if (f[1] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[9] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[17] <= 243500LL) {
                                return 1;
                            } else {
                                if (f[1] <= 111500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[9] <= 500LL) {
                            if (f[16] <= 250500LL) {
                                if (f[16] <= 249500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 214000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 249500LL) {
                                if (f[0] <= 86500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 268500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[18] <= 728500LL) {
                        if (f[16] <= 327500LL) {
                            if (f[19] <= 326500LL) {
                                if (f[17] <= 293500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 25500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[5] <= 540500LL) {
                                if (f[18] <= 539500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 590500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 730500LL) {
                            if (f[0] <= 22500LL) {
                                if (f[17] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[5] <= 729500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[16] <= 816000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[17] <= 768500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[18] <= 319500LL) {
                    if (f[17] <= 318500LL) {
                        if (f[17] <= 304500LL) {
                            if (f[1] <= 32500LL) {
                                if (f[18] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 309000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 222000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[1] <= 56000LL) {
                            if (f[19] <= 247000LL) {
                                if (f[1] <= 39000LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[1] <= 46500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[17] <= 347500LL) {
                        if (f[17] <= 346500LL) {
                            return 1;
                        } else {
                            if (f[0] <= 194000LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        }
                    } else {
                        if (f[0] <= 238500LL) {
                            if (f[16] <= 839500LL) {
                                if (f[17] <= 838500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[16] <= 621000LL) {
                                if (f[5] <= 619500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    }
}


static __always_inline int eshield_rf_tree_3(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[17] <= 1024500LL) {
        if (f[17] <= 177500LL) {
            if (f[7] <= 7714388LL) {
                if (f[19] <= 34500LL) {
                    if (f[1] <= 4500LL) {
                        if (f[16] <= 73125LL) {
                            if (f[17] <= 172500LL) {
                                if (f[19] <= 9500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[9] <= 18500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[1] <= 2500LL) {
                                return 1;
                            } else {
                                if (f[7] <= 124510LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 89500LL) {
                            if (f[5] <= 15000LL) {
                                return 1;
                            } else {
                                if (f[5] <= 77500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[17] <= 92500LL) {
                        if (f[19] <= 87500LL) {
                            if (f[16] <= 73500LL) {
                                if (f[18] <= 72500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            if (f[0] <= 3500LL) {
                                if (f[19] <= 89500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    } else {
                        if (f[18] <= 125500LL) {
                            return 1;
                        } else {
                            if (f[1] <= 500LL) {
                                if (f[5] <= 165000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 126500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        } else {
            if (f[9] <= 1500LL) {
                if (f[19] <= 21500LL) {
                    if (f[2] <= 32500LL) {
                        if (f[20] <= 500LL) {
                            if (f[10] <= 500LL) {
                                return 1;
                            } else {
                                if (f[0] <= 9500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    if (f[0] <= 8500LL) {
                        if (f[0] <= 6500LL) {
                            if (f[1] <= 500LL) {
                                if (f[18] <= 317500LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[19] <= 26500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[0] <= 7500LL) {
                                if (f[10] <= 500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 328000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 272500LL) {
                            if (f[10] <= 500LL) {
                                if (f[17] <= 248500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 32500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 102500LL) {
                                if (f[17] <= 319500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 350500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            } else {
                if (f[2] <= 3500LL) {
                    if (f[6] <= 1619285LL) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 0;
                }
            }
        }
    } else {
        if (f[6] <= 251051392000LL) {
            if (f[11] <= 62000LL) {
                if (f[13] <= 161LL) {
                    if (f[2] <= 72500LL) {
                        if (f[11] <= 27000LL) {
                            if (f[18] <= 42500LL) {
                                if (f[19] <= 20007LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[12] <= 8500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[2] <= 78000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    }
                } else {
                    if (f[5] <= 62026500LL) {
                        if (f[13] <= 169LL) {
                            if (f[17] <= 1278500LL) {
                                return 0;
                            } else {
                                if (f[7] <= 86375105LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[10] <= 500LL) {
                                if (f[7] <= 185210LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 734875LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                return 1;
            }
        } else {
            if (f[2] <= 35000LL) {
                if (f[18] <= 192500LL) {
                    return 1;
                } else {
                    if (f[9] <= 4000LL) {
                        return 0;
                    } else {
                        if (f[7] <= 2816175656LL) {
                            if (f[5] <= 6985500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            if (f[16] <= 1166333LL) {
                                if (f[7] <= 5662310500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[18] <= 217500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                }
            } else {
                return 1;
            }
        }
    }
}


static __always_inline int eshield_rf_tree_4(const __s64 f[ESHIELD_DT_NFEAT])
{
    if (f[5] <= 1024500LL) {
        if (f[19] <= 32500LL) {
            if (f[20] <= 500LL) {
                if (f[17] <= 80000LL) {
                    if (f[12] <= 1500LL) {
                        if (f[19] <= 26500LL) {
                            if (f[0] <= 15500LL) {
                                if (f[19] <= 8500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (f[17] <= 250000LL) {
                        if (f[17] <= 248000LL) {
                            return 1;
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[17] <= 426000LL) {
                            if (f[18] <= 418500LL) {
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 1;
                        }
                    }
                }
            } else {
                if (f[3] <= 3500LL) {
                    if (f[6] <= 12468636LL) {
                        if (f[5] <= 192500LL) {
                            if (f[18] <= 43500LL) {
                                if (f[12] <= 2500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[17] <= 102000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[16] <= 111250LL) {
                                if (f[5] <= 229000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 787LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[6] <= 12493790LL) {
                            return 1;
                        } else {
                            if (f[0] <= 12500LL) {
                                if (f[18] <= 42500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        }
                    }
                } else {
                    if (f[0] <= 12500LL) {
                        if (f[18] <= 41000LL) {
                            if (f[3] <= 5500LL) {
                                if (f[6] <= 20438954LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 48056LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        if (f[6] <= 649071LL) {
                            if (f[5] <= 728500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 0;
                        }
                    }
                }
            }
        } else {
            if (f[5] <= 92500LL) {
                if (f[16] <= 87500LL) {
                    if (f[10] <= 500LL) {
                        if (f[9] <= 500LL) {
                            if (f[19] <= 73500LL) {
                                if (f[16] <= 72500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[0] <= 16000LL) {
                            if (f[17] <= 84500LL) {
                                return 0;
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    }
                } else {
                    if (f[0] <= 3500LL) {
                        if (f[1] <= 19500LL) {
                            if (f[16] <= 89000LL) {
                                return 0;
                            } else {
                                if (f[1] <= 4500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            } else {
                if (f[18] <= 327500LL) {
                    if (f[1] <= 500LL) {
                        if (f[5] <= 165000LL) {
                            if (f[17] <= 142000LL) {
                                return 1;
                            } else {
                                if (f[18] <= 163500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 240500LL) {
                                return 1;
                            } else {
                                if (f[18] <= 243000LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    } else {
                        if (f[5] <= 326500LL) {
                            if (f[0] <= 31500LL) {
                                if (f[19] <= 250500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[18] <= 269500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 41500LL) {
                                return 0;
                            } else {
                                if (f[1] <= 25000LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                } else {
                    if (f[1] <= 1500LL) {
                        if (f[10] <= 500LL) {
                            if (f[16] <= 395500LL) {
                                if (f[16] <= 394500LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[19] <= 814500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        if (f[16] <= 350500LL) {
                            if (f[19] <= 349500LL) {
                                if (f[16] <= 336500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[0] <= 21500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        } else {
                            if (f[19] <= 727500LL) {
                                if (f[17] <= 965500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[5] <= 730500LL) {
                                    return 1;
                                } else {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (f[19] <= 17500LL) {
            if (f[6] <= 26085242000LL) {
                return 0;
            } else {
                return 1;
            }
        } else {
            if (f[7] <= 215220648LL) {
                if (f[8] <= 42500LL) {
                    if (f[7] <= 154155484LL) {
                        if (f[16] <= 1162417LL) {
                            if (f[18] <= 52500LL) {
                                if (f[19] <= 52179LL) {
                                    return 0;
                                } else {
                                    return 1;
                                }
                            } else {
                                if (f[1] <= 19000LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[5] <= 6880000LL) {
                                if (f[19] <= 62750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[16] <= 1166417LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    } else {
                        if (f[16] <= 1165583LL) {
                            if (f[18] <= 207500LL) {
                                if (f[18] <= 196500LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                if (f[7] <= 190693961LL) {
                                    return 1;
                                } else {
                                    return 0;
                                }
                            }
                        } else {
                            if (f[6] <= 248708008000LL) {
                                if (f[7] <= 176604445LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 1;
                            }
                        }
                    }
                } else {
                    return 1;
                }
            } else {
                if (f[12] <= 35000LL) {
                    if (f[5] <= 6200000LL) {
                        return 0;
                    } else {
                        if (f[18] <= 192500LL) {
                            return 1;
                        } else {
                            if (f[7] <= 229829672LL) {
                                return 1;
                            } else {
                                if (f[16] <= 1163750LL) {
                                    return 0;
                                } else {
                                    return 0;
                                }
                            }
                        }
                    }
                } else {
                    return 1;
                }
            }
        }
    }
}


static __always_inline int eshield_rf_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])
{
    int votes = 0;
    votes += eshield_rf_tree_0(f);
    votes += eshield_rf_tree_1(f);
    votes += eshield_rf_tree_2(f);
    votes += eshield_rf_tree_3(f);
    votes += eshield_rf_tree_4(f);
    return (votes >= 3) ? 1 : 0;
}

static const __s64 nn_mean_x1000[] = { 92420LL, 92126LL, 6506LL, 6506LL, 0LL, 3779457LL, 181984589031LL, 21740670LL, 1265LL, 683LL, 157LL, 3895LL, 2611LL, 77LL, 61LL, 939LL, 693540LL, 756494LL, 640790LL, 395552LL, 110LL };
static const __s64 nn_inv_std_q10[] = { 0LL, 0LL, 0LL, 0LL, 1LL, 0LL, 0LL, 0LL, 0LL, 0LL, 3LL, 0LL, 0LL, 5LL, 5LL, 5LL, 0LL, 0LL, 0LL, 0LL, 3LL };
static const __s64 nn_w0_q10[] = { -23LL, 315LL, 201LL, 12LL, -156LL, -271LL, -281LL, 278LL, 92LL, 70LL, -260LL, 405LL, 163LL, -67LL, -207LL, -107LL, -46LL, -71LL, -23LL, -103LL, 201LL, -366LL, -172LL, -9LL, 16LL, 271LL, -333LL, 89LL, 131LL, -262LL, 86LL, -173LL, -385LL, 331LL, 344LL, 93LL, -33LL, -292LL, -20LL, -20LL, -233LL, -108LL, -238LL, 318LL, -231LL, 158LL, -154LL, 88LL, 62LL, -297LL, 307LL, 183LL, 418LL, 145LL, 8LL, 331LL, -151LL, -206LL, -468LL, -117LL, 31LL, -149LL, 254LL, -52LL, -150LL, 141LL, -538LL, 345LL, -575LL, 299LL, 232LL, -335LL, -395LL, 240LL, 131LL, 258LL, 179LL, -478LL, -171LL, -279LL, 229LL, 33LL, -223LL, -337LL, -52LL, -117LL, 302LL, 73LL, 302LL, -59LL, -218LL, 61LL, 178LL, 174LL, 172LL, 21LL, 16LL, 62LL, -617LL, -134LL, -605LL, 57LL, -83LL, -121LL, 226LL, -150LL, -73LL, 276LL, -195LL, -476LL, -218LL, -247LL, 275LL, 160LL, -15LL, 219LL, 287LL, -212LL, 414LL, 5LL, 247LL, 233LL, -81LL, -354LL, -190LL, 82LL, 205LL, 274LL, -1LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 1LL, 0LL, 0LL, 0LL, 0LL, 0LL, 0LL, 132LL, -194LL, 102LL, -567LL, 163LL, -134LL, -368LL, -315LL, 102LL, 122LL, -279LL, -18LL, -377LL, 42LL, -184LL, 149LL, -156LL, 326LL, -303LL, -124LL, -246LL, 435LL, 277LL, -210LL, 58LL, 251LL, -61LL, -14LL, -112LL, -163LL, 317LL, 443LL, 114LL, -368LL, 85LL, -62LL, 197LL, 283LL, 38LL, 101LL, -409LL, -143LL, 291LL, -22LL, -532LL, -307LL, 176LL, -266LL, -310LL, -26LL, 98LL, 109LL, -330LL, 271LL, -174LL, -192LL, 224LL, -113LL, 156LL, 103LL, -294LL, -512LL, -29LL, -110LL, -149LL, 147LL, 91LL, 101LL, 114LL, 135LL, -162LL, -31LL, -231LL, -61LL, 74LL, -340LL, -522LL, 155LL, -129LL, 292LL, 323LL, 170LL, -139LL, -193LL, 232LL, -31LL, 291LL, 315LL, 189LL, -440LL, -250LL, 276LL, -507LL, -439LL, 108LL, 388LL, 188LL, -237LL, -238LL, -113LL, 276LL, -249LL, -140LL, 276LL, 86LL, 182LL, 224LL, -142LL, -336LL, 144LL, 318LL, 287LL, 193LL, 99LL, -53LL, 221LL, 68LL, 239LL, 254LL, 214LL, -185LL, -14LL, -405LL, -1LL, -251LL, 31LL, 62LL, -201LL, 125LL, -561LL, -265LL, 110LL, -3LL, -417LL, -42LL, 154LL, -153LL, 53LL, -410LL, -278LL, -80LL, 82LL, 12LL, 86LL, 371LL, -108LL, -67LL, 151LL, -116LL, -152LL, -410LL, -230LL, 249LL, 274LL, 175LL, -13LL, -172LL, -180LL, -186LL, -103LL, 243LL, 94LL, -95LL, 183LL, 25LL, 204LL, 35LL, -66LL, -198LL, -51LL, 19LL, -239LL, -241LL, -227LL, -470LL, 174LL, 105LL, 9LL, -267LL, -176LL, -6LL, -259LL, -105LL, -40LL, 208LL, 55LL, -541LL, -64LL, 27LL, -21LL, 233LL, 49LL, -87LL, -579LL, 253LL, -600LL, 27LL, 372LL, -73LL, -132LL, 141LL, -55LL, 63LL, 315LL, -273LL, 251LL, 227LL, -230LL, -316LL, -438LL, -298LL, -134LL, 136LL, -189LL, -219LL, 291LL, -336LL, 250LL, -227LL, -141LL, 269LL, 56LL, 261LL, 249LL, 266LL, -446LL, -188LL, -48LL, 175LL, 311LL, -179LL, -107LL, 125LL, -80LL, 369LL, 207LL, -213LL, 108LL, 251LL, -288LL, 200LL, 74LL, 160LL, -143LL, 256LL, 13LL, -293LL, 238LL, -397LL, -57LL, 172LL, 264LL, 135LL, 186LL, -4LL, -167LL, -24LL, -189LL, 207LL, -66LL, 266LL, -442LL, -180LL, -353LL, -115LL, -84LL, 185LL, -38LL, -456LL, -287LL, -12LL, -68LL, -339LL, -403LL, 141LL, -348LL, 38LL, 182LL, -294LL, -271LL, 117LL, 4LL, -303LL, 232LL, 345LL, 347LL, 145LL, -146LL, -141LL, -93LL, 195LL, -326LL, 248LL, -199LL, -131LL, -392LL, 21LL, -332LL, -231LL, -252LL, -92LL, 103LL, 5LL, 298LL, -105LL, -311LL, 288LL, -45LL, 329LL, -230LL, 229LL, -261LL, 262LL, 52LL, 263LL, -171LL, 171LL, 291LL, 17LL, 150LL, -11LL, 252LL, -67LL, 332LL, 309LL, -382LL, -25LL, 365LL, 226LL, -4LL, 52LL, -165LL, -21LL, 42LL, -49LL, 78LL, -272LL, 490LL, 301LL, -9LL, 15LL, -237LL, 311LL, 74LL, -225LL, 250LL, 299LL, 187LL, 22LL, 111LL, -57LL, 331LL, 559LL, -283LL, -444LL, -215LL, 329LL, 415LL, -280LL, 108LL, -353LL, 274LL, 78LL, 160LL, 52LL, -248LL, -206LL, -268LL, 60LL, 95LL, 547LL, 606LL, -227LL, 155LL, 237LL, 538LL, -102LL, -198LL, -204LL, 391LL, 223LL, -173LL, 114LL, -35LL, 324LL, -333LL, 23LL, -180LL, 395LL, 18LL, 112LL, 40LL, -62LL, 207LL, -242LL, -253LL, -361LL, 85LL, 0LL, -13LL, -215LL, -403LL, -144LL, 223LL, -101LL, -258LL, -175LL, 607LL, -170LL, -9LL, 156LL, 40LL, 300LL, 376LL, 282LL, -211LL, 495LL, 147LL, -266LL, -71LL, 425LL, 195LL, -93LL, 140LL, -375LL, -346LL, -366LL, -367LL, -74LL, -381LL, 170LL, -103LL, -267LL, 232LL, 262LL, 385LL, -403LL, -47LL, -290LL, -86LL, 72LL, -452LL, -157LL, -131LL, 174LL, -206LL, -108LL, 8LL, 227LL, -73LL, 98LL, 131LL, -181LL, 113LL, 282LL, -250LL, -269LL, 236LL, 187LL, -301LL, -111LL, -129LL, 71LL, 194LL, -160LL, -68LL, 176LL, -14LL, -296LL, 102LL, 193LL, 87LL, 138LL, -391LL, 28LL, 86LL, -88LL, -143LL, -44LL, -516LL, 29LL, -436LL, -80LL, -479LL, 405LL, -64LL, 9LL, 109LL, 62LL, -202LL, -65LL, 201LL, -22LL, 83LL, -403LL, -280LL, 86LL, -91LL, 100LL, -79LL, 445LL, 107LL, -330LL, -214LL, -365LL, 0LL, -392LL, -219LL, -56LL, -374LL, 173LL };
static const __s64 nn_b0_q20[] = { -106118LL, -253251LL, 224325LL, 313205LL, 7111LL, 10409LL, 525178LL, 417810LL, 280216LL, -14194LL, -361681LL, 222432LL, 261859LL, 239087LL, -4984LL, 2196LL, 456484LL, -168658LL, 45517LL, -87436LL, -267264LL, -41033LL, -262574LL, 227461LL, -287927LL, 250786LL, -186161LL, 200591LL, -104375LL, -233499LL, -127928LL, -290504LL };
static const __s64 nn_w1_q10[] = { -432LL, 264LL, 30LL, 48LL, -41LL, -54LL, 327LL, 39LL, -10LL, 115LL, 108LL, 453LL, 324LL, 449LL, -396LL, 39LL, 553LL, -330LL, -530LL, 309LL, 23LL, 449LL, -311LL, 348LL, 0LL, -244LL, -317LL, 195LL, 76LL, -1LL, -3LL, 304LL, -300LL, 250LL, 323LL, -314LL, 78LL, -289LL, 301LL, -175LL, -35LL, 454LL, 79LL, 137LL, 414LL, 230LL, -354LL, 157LL, 77LL, -33LL, -239LL, 146LL, 150LL, 42LL, 359LL, 145LL, -55LL, -134LL, -83LL, 223LL, -321LL, 112LL, 128LL, 242LL, -74LL, 264LL, 23LL, 169LL, -203LL, -93LL, 322LL, -720LL, -109LL, 376LL, 266LL, 170LL, 255LL, 34LL, -165LL, -205LL, -238LL, 342LL, -225LL, -27LL, -64LL, 384LL, -234LL, 138LL, -29LL, 38LL, -487LL, 212LL, 270LL, 17LL, 196LL, 367LL, 153LL, -311LL, 173LL, 37LL, -20LL, 231LL, 390LL, 340LL, -73LL, -190LL, 461LL, 224LL, -318LL, 285LL, 334LL, 53LL, -13LL, -29LL, 67LL, -263LL, 298LL, -334LL, -31LL, -138LL, 0LL, 464LL, 51LL, -43LL, 244LL, 36LL, -239LL, -152LL, -220LL, -178LL, 336LL, -16LL, 289LL, -35LL, 211LL, 75LL, -378LL, 170LL, -126LL, 309LL, -200LL, -7LL, -221LL, 379LL, 158LL, 226LL, -572LL, 333LL, -377LL, 484LL, -313LL, -309LL, -1LL, -220LL, -149LL, -513LL, 77LL, -193LL, 158LL, 97LL, -43LL, 55LL, -291LL, -201LL, 220LL, 371LL, -136LL, -62LL, 0LL, -50LL, -408LL, -266LL, 14LL, 75LL, -296LL, -157LL, -292LL, 111LL, -290LL, -383LL, 284LL, -333LL, 191LL, -253LL, -308LL, -80LL, 217LL, 322LL, 308LL, -14LL, 60LL, -292LL, -78LL, 389LL, -315LL, -220LL, -275LL, -251LL, -172LL, 17LL, -93LL, 179LL, 205LL, -227LL, -253LL, -134LL, 148LL, -95LL, 84LL, 83LL, 408LL, -156LL, -49LL, 292LL, 328LL, -438LL, 0LL, 79LL, 409LL, 284LL, 53LL, -125LL, -183LL, -108LL, 188LL, -32LL, -394LL, 351LL, 299LL, 95LL, -224LL, -253LL, -113LL, 218LL, -380LL, -9LL, -279LL, -14LL, 171LL, 366LL, -307LL, -237LL, -2LL, 114LL, 349LL, -84LL, 233LL, -111LL, -256LL, 478LL, 107LL, 5LL, 117LL, -293LL, -349LL, 35LL, -303LL, 161LL, -63LL, -114LL, -155LL, -76LL, 279LL, -413LL, -25LL, -33LL, 179LL, 297LL, 185LL, -240LL, -304LL, -172LL, 100LL, -295LL, -147LL, 102LL, -152LL, 258LL, -258LL, -357LL, 19LL, -94LL, 27LL, -93LL, -225LL, 195LL, 270LL, 197LL, -163LL, 52LL, 76LL, -347LL, 349LL, -289LL, 383LL, -138LL, -50LL, 323LL, 329LL, 211LL, 295LL, 155LL, 118LL, 182LL, 80LL, 106LL, -241LL, 530LL, 230LL, -91LL, 107LL, 427LL, -264LL, 148LL, 268LL, -451LL, 42LL, -220LL, 422LL, 419LL, 690LL, -81LL, 89LL, 614LL, -273LL, 627LL, -390LL, 261LL, 0LL, -248LL, -278LL, 3LL, -273LL, 22LL, 27LL, 7LL, 126LL, 333LL, -303LL, 218LL, 189LL, 198LL, -268LL, -260LL, 234LL, -488LL, 157LL, -100LL, 148LL, 137LL, 452LL, 14LL, 102LL, -99LL, -70LL, -42LL, 383LL, 196LL, 359LL, -257LL, -79LL, 313LL, 130LL, -170LL, 6LL, -64LL, -257LL, -265LL, -428LL, -225LL, 464LL, -128LL, -18LL, 124LL, -139LL, 228LL, 5LL, -142LL, -10LL, 333LL, 373LL, 25LL, 27LL, -306LL, 496LL, -258LL, -2LL, 225LL, -12LL, 179LL, -273LL, 220LL, -41LL, -292LL, 21LL, -218LL, -426LL, 241LL, 406LL, 407LL, 211LL, -242LL, -19LL, 109LL, 201LL, -265LL, 367LL, -371LL, -40LL, 66LL, 196LL, 96LL, -286LL, 284LL, -154LL, -320LL, 425LL, 475LL, 191LL, 378LL, -9LL, 191LL, -358LL, -45LL, -88LL, -338LL, 20LL, -130LL, -586LL, -316LL, 249LL, -176LL, 195LL, 98LL, 352LL, -57LL, 338LL, -204LL, 298LL, -228LL, 0LL, 389LL, 419LL, 255LL, 417LL, 325LL, 109LL, 74LL, 165LL, 76LL, -70LL, 236LL, -251LL, 347LL, 263LL, -129LL, 197LL, -184LL, -196LL, 162LL, -256LL, 213LL, 282LL, 23LL, -138LL, -83LL, -116LL, 451LL, 16LL, -67LL, -95LL, 99LL, 167LL, -293LL, 216LL, -70LL, 258LL, -185LL, 185LL, 407LL, -51LL, 685LL, 131LL, -14LL, -218LL, 285LL, -458LL, 128LL, -125LL, 47LL, -353LL, 193LL, 304LL, 271LL, 265LL, 90LL, 136LL, -290LL, -501LL, -149LL, -11LL, 204LL, 253LL, -50LL, -193LL, 333LL, -28LL, -63LL, -241LL, 183LL, 167LL, -161LL };
static const __s64 nn_b1_q20[] = { -305225LL, 196316LL, 494156LL, -252485LL, 470873LL, -258086LL, 62787LL, 259191LL, -92664LL, 252212LL, 128113LL, -39408LL, 455328LL, 48837LL, 320053LL, -318029LL };
static const __s64 nn_w2_q10[] = { -726LL, -747LL, 808LL, -422LL, 566LL, -158LL, 808LL, -536LL, 412LL, 508LL, 473LL, 494LL, 518LL, 125LL, -571LL, -721LL };
static const __s64 nn_b2_q20 = 653624LL;

static __always_inline int eshield_nn_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT],
                                                 struct eshield_nn_scratch *sc)
{
    for (int i = 0; i < 21; i++)
        sc->x[i] = ((f[i] - nn_mean_x1000[i]) * nn_inv_std_q10[i]);

    for (int j = 0; j < 32; j++) {
        __s64 acc = nn_b0_q20[j];
        for (int i = 0; i < 21; i++)
            acc += (sc->x[i] * nn_w0_q10[i * 32 + j]) >> 10;
        sc->h1[j] = acc > 0 ? (acc >> 10) : 0;
    }

    for (int k = 0; k < 16; k++) {
        __s64 acc = nn_b1_q20[k];
        for (int j = 0; j < 32; j++)
            acc += sc->h1[j] * nn_w1_q10[j * 16 + k];
        sc->h2[k] = acc > 0 ? (acc >> 10) : 0;
    }

    __s64 out = nn_b2_q20;
    for (int k = 0; k < 16; k++)
        out += sc->h2[k] * nn_w2_q10[k];
    return out > 0 ? 1 : 0;
}

#endif /* ESHIELD_ML_MODELS_H */
