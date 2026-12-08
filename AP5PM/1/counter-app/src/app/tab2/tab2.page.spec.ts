import { ComponentFixture, TestBed } from '@angular/core/testing';
import { signal } from '@angular/core';
import { SavedCounter } from '../models/saved-counter';
import { CounterService } from '../services/counter.service';

import { Tab2Page } from './tab2.page';

describe('Tab2Page', () => {
  let component: Tab2Page;
  let fixture: ComponentFixture<Tab2Page>;
  const counters = signal<SavedCounter[]>([]);

  beforeEach(async () => {
    counters.set([]);
    TestBed.configureTestingModule({
      providers: [
        {
          provide: CounterService,
          useValue: {
            counters: counters.asReadonly(),
            initialized: signal(true).asReadonly(),
            initialize: () => Promise.resolve(),
            remove: () => Promise.resolve(),
            clear: () => Promise.resolve(),
          },
        },
      ],
    });
    fixture = TestBed.createComponent(Tab2Page);
    component = fixture.componentInstance;
    fixture.detectChanges();
  });

  it('should create', () => {
    expect(component).toBeTruthy();
  });

  it('should display the minimum and maximum saved counter values', () => {
    counters.set([
      { id: 'low', name: 'Low', value: -4, createdAt: '2026-01-01T00:00:00.000Z' },
      { id: 'high', name: 'High', value: 12, createdAt: '2026-01-02T00:00:00.000Z' },
      { id: 'middle', name: 'Middle', value: 3, createdAt: '2026-01-03T00:00:00.000Z' },
    ]);
    fixture.detectChanges();

    const renderedText = fixture.nativeElement.textContent;
    expect(renderedText).toContain('Nejmenší hodnota:');
    expect(renderedText).toContain('-4');
    expect(renderedText).toContain('Největší hodnota:');
    expect(renderedText).toContain('12');
  });
});
