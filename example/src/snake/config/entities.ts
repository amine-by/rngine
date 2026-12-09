import type { EntityInitializer } from 'rngine';
import { getAssets } from '../../assets/assetsManager';
import { CELL, COLS, HALF_CELL, ROWS } from './consts';

const { Food, Head, Body, Tail } = getAssets('Snake');

export const entities: EntityInitializer[] = [
  {
    id: 'food',
    px: Math.floor(Math.random() * COLS) * CELL + HALF_CELL,
    py: Math.floor(Math.random() * ROWS) * CELL + HALF_CELL,
    shape: { width: CELL, height: CELL },
    isSensor: true,
    tile: {
      asset: Food,
    },
  },
  {
    id: 'snake_head',
    px: 10 * CELL + HALF_CELL,
    py: 10 * CELL + HALF_CELL,
    shape: { width: CELL, height: CELL },
    isSensor: true,
    tile: {
      asset: Head,
    },
  },
  {
    id: 'snake_body_001',
    px: 11 * CELL + HALF_CELL,
    py: 10 * CELL + HALF_CELL,
    shape: { width: CELL, height: CELL },
    isSensor: true,
    tile: {
      asset: Body,
    },
  },
  {
    id: 'snake_body_002',
    px: 12 * CELL + HALF_CELL,
    py: 10 * CELL + HALF_CELL,
    shape: { width: CELL, height: CELL },
    isSensor: true,
    tile: {
      asset: Tail,
    },
  },
];
