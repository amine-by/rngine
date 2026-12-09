import {
  pause,
  spawn,
  updateEntities,
  type EntityUpdate,
  type System,
} from 'rngine';
import { setGameState, snakeState } from './state';
import { CELL, COLS, HALF_CELL, ROWS } from './consts';
import { getAssets } from '../../assets/assetsManager';

const { Head, Body_Turning, Body, Tail } = getAssets('Snake');

export const systems: System[] = [
  {
    entities: ['food', 'snake_head', 'snake_body'],
    onTick: ({ entities }) => {
      const updates: (Omit<EntityUpdate, 'px' | 'py'> & {
        px: number;
        py: number;
      })[] = [
        {
          id: entities![1]!.id,
          px: entities![1]!.px,
          py: entities![1]!.py,
        },
      ];

      switch (snakeState.direction) {
        case 'UP':
          updates[0]!.py -= CELL;
          break;
        case 'DOWN':
          updates[0]!.py += CELL;
          break;
        case 'LEFT':
          updates[0]!.px -= CELL;
          break;
        case 'RIGHT':
          updates[0]!.px += CELL;
          break;
      }

      if (
        updates[0]!.px < 0 ||
        updates[0]!.py < 0 ||
        updates[0]!.px + CELL > CELL * COLS + HALF_CELL ||
        updates[0]!.py + CELL > CELL * ROWS + HALF_CELL
      ) {
        pause();
        setGameState('OVER');
        return;
      }

      for (let i = 2; i < entities!.length; i++) {
        if (
          updates[0]!.px === entities![i - 1]!.px &&
          updates[0]!.py === entities![i - 1]!.py
        ) {
          pause();
          setGameState('OVER');
          return;
        }

        updates.push({
          id: entities![i]!.id,
          px: entities![i - 1]!.px,
          py: entities![i - 1]!.py,
        });
      }

      if (
        entities![1]!.px === entities![0]!.px &&
        entities![1]!.py === entities![0]!.py
      ) {
        updates.push({
          id: 'food',
          px: Math.floor(Math.random() * COLS) * CELL + HALF_CELL,
          py: Math.floor(Math.random() * ROWS) * CELL + HALF_CELL,
        });

        spawn({
          id: `snake_body_${
            entities!.length - 1 < 10
              ? '00'
              : entities!.length - 1 < 100
                ? '0'
                : ''
          }${entities!.length - 1}`,
          px: entities![entities!.length - 1]!.px,
          py: entities![entities!.length - 1]!.py,
          shape: { width: CELL, height: CELL },
          isSensor: true,
        });
      }
      updateEntities(updates);
    },
  },
  {
    entities: ['snake_head', 'snake_body'],
    onTick: ({ entities }) => {
      const updates: EntityUpdate[] = [];
      const HEAD_ASSET_MAP = {
        UP: { asset: Head, angle: Math.PI / 2 },
        DOWN: { asset: Head, angle: -Math.PI / 2 },
        LEFT: { asset: Head, angle: 0 },
        RIGHT: { asset: Head, angle: Math.PI },
      };

      updates.push({
        id: entities![0]!.id,
        angle: HEAD_ASSET_MAP[snakeState.direction].angle,
        tile: {
          asset: HEAD_ASSET_MAP[snakeState.direction].asset,
        },
      });

      const BODY_ASSET_MAP = {
        LEFT_UP: { asset: Body_Turning, angle: 0 },
        DOWN_RIGHT: {
          asset: Body_Turning,
          angle: Math.PI,
        },
        DOWN_LEFT: {
          asset: Body_Turning,
          angle: -Math.PI / 2,
        },
        RIGHT_UP: { asset: Body_Turning, angle: Math.PI / 2 },
        HORIZONTAL: {
          asset: Body,
          angle: 0,
        },
        VERTICAL: {
          asset: Body,
          angle: Math.PI / 2,
        },
      };

      let bodyKey: keyof typeof BODY_ASSET_MAP;

      for (let i = 1; i < entities!.length - 1; i++) {
        const previousPx = entities![i - 1]!.px;
        const previousPy = entities![i - 1]!.py;
        const currentPx = entities![i]!.px;
        const currentPy = entities![i]!.py;
        const nextPx = entities![i + 1]!.px;
        const nextPy = entities![i + 1]!.py;

        if (previousPx === currentPx && currentPx === nextPx) {
          bodyKey = 'VERTICAL';
        } else if (previousPy === currentPy && currentPy === nextPy) {
          bodyKey = 'HORIZONTAL';
        } else {
          const dirTowardHead =
            previousPx > currentPx
              ? 'RIGHT'
              : previousPx < currentPx
                ? 'LEFT'
                : previousPy > currentPy
                  ? 'DOWN'
                  : 'UP';

          const dirTowardTail =
            nextPx > currentPx
              ? 'RIGHT'
              : nextPx < currentPx
                ? 'LEFT'
                : nextPy > currentPy
                  ? 'DOWN'
                  : 'UP';

          const pair = [dirTowardHead, dirTowardTail].sort().join('_') as
            'LEFT_UP' | 'DOWN_RIGHT' | 'DOWN_LEFT' | 'RIGHT_UP';

          bodyKey = pair;
        }

        updates.push({
          id: entities![i]!.id,
          angle: BODY_ASSET_MAP[bodyKey].angle,
          tile: {
            asset: BODY_ASSET_MAP[bodyKey].asset,
          },
        });
      }

      const TAIL_ASSET_MAP = {
        UP: { asset: Tail, angle: -Math.PI / 2 },
        DOWN: { asset: Tail, angle: Math.PI / 2 },
        LEFT: { asset: Tail, angle: Math.PI },
        RIGHT: { asset: Tail, angle: 0 },
      };

      let tailKey: keyof typeof TAIL_ASSET_MAP;

      if (
        entities![entities!.length - 1]!.px ===
        entities![entities!.length - 2]!.px
      ) {
        if (
          entities![entities!.length - 1]!.py >
          entities![entities!.length - 2]!.py
        ) {
          tailKey = 'DOWN';
        } else {
          tailKey = 'UP';
        }
      } else {
        if (
          entities![entities!.length - 1]!.px >
          entities![entities!.length - 2]!.px
        ) {
          tailKey = 'RIGHT';
        } else {
          tailKey = 'LEFT';
        }
      }
      updates.push({
        id: entities![entities!.length - 1]!.id,
        angle: TAIL_ASSET_MAP[tailKey].angle,
        tile: {
          asset: TAIL_ASSET_MAP[tailKey].asset,
        },
      });

      updateEntities(updates);

      return;
    },
  },
];
