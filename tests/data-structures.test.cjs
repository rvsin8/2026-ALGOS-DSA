const test = require('node:test');
const assert = require('node:assert/strict');
const { VehicleSize, Car, Truck, Motorcycle, ParkingSpot, ParkingLevel, ParkingLot } = require('../JAVASCRIPT/LLD/parking_lot.js');
const { LRUCache } = require('../JAVASCRIPT/DESIGN/lru_cache.js');

test('spot occupancy, fit, and release', () => {
  const spot = new ParkingSpot(1, VehicleSize.CAR);
  assert.equal(spot.park(new Truck('T')), false);
  assert.equal(spot.park(new Motorcycle('M')), true);
  assert.equal(spot.isAvailable(), false);
  assert.equal(spot.park(new Car('C')), false);
  spot.unpark();
  assert.equal(spot.isAvailable(), true);
});

test('single level rejects duplicate registration and tracks capacity', () => {
  const level = new ParkingLevel(1, [new ParkingSpot(1, VehicleSize.CAR), new ParkingSpot(2, VehicleSize.CAR)]);
  assert.equal(level.getAvailableSpots(), 2);
  assert.ok(level.parkVehicle(new Car('C')));
  assert.equal(level.parkVehicle(new Car('C')), null);
  assert.equal(level.getAvailableSpots(), 1);
  assert.equal(level.unparkVehicle('C'), true);
  assert.equal(level.unparkVehicle('C'), false);
  assert.equal(level.getAvailableSpots(), 2);
});

test('lot rejects duplicate plates across levels and supports reentry after exit', () => {
  const lot = new ParkingLot();
  assert.equal(new ParkingLot(), lot);
  lot.addLevel(new ParkingLevel(1, [new ParkingSpot(1, VehicleSize.CAR)]));
  lot.addLevel(new ParkingLevel(2, [new ParkingSpot(2, VehicleSize.TRUCK)]));
  assert.ok(lot.parkVehicle(new Car('C')));
  assert.equal(lot.parkVehicle(new Car('C')), null);
  assert.ok(lot.parkVehicle(new Truck('T')));
  assert.equal(lot.parkVehicle(new Car('X')), null);
  assert.deepEqual(lot.getAvailability(), [{levelId:1,available:0},{levelId:2,available:0}]);
  assert.equal(lot.unparkVehicle('C'), true);
  assert.ok(lot.parkVehicle(new Car('C')));
  assert.equal(lot.unparkVehicle('missing'), false);
});

test('LRU access refreshes recency and update does not evict another entry', () => {
  const c = new LRUCache(2);
  c.put(1,'a'); c.put(2,'b'); assert.equal(c.get(1),'a');
  c.put(3,'c'); assert.equal(c.get(2),-1);
  c.put(1,'A'); assert.equal(c.get(1),'A'); assert.equal(c.get(3),'c');
});
test('zero-capacity cache never stores; invalid capacities fail early', () => {
  const c = new LRUCache(0); c.put(1,'a'); assert.equal(c.get(1),-1);
  for (const v of [-1,1.5,NaN,Infinity]) assert.throws(() => new LRUCache(v), RangeError);
});
