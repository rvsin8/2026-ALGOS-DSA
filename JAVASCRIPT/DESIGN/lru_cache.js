class LRUCache {
    constructor(capacity) {
      if (!Number.isInteger(capacity) || capacity < 0) throw new RangeError("capacity must be a nonnegative integer");
      this.capacity = capacity;
      this.map = new Map();
    }
  
    put(key, value) {
      if (this.capacity === 0) return;
      if (this.map.has(key)) this.map.delete(key);
      if (this.map.size >= this.capacity) {
        const firstKey = this.map.keys().next().value;
        this.map.delete(firstKey)
      }
      this.map.set(key, value)
    }
  
    get(key) {
      if (!this.map.has(key)) return -1;
      const value = this.map.get(key);
      this.map.delete(key);
      this.map.set(key, value);
      return value;
    }
  };
  
module.exports = { LRUCache };
