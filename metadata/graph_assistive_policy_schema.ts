import { z } from 'zod';

import { InstitutionalGraphEvaluationTargetTypeSchema } from './institutional-graph-evaluation-run';

export const InstitutionalGraphAssistivePolicyTaskSchema = z.object({
  targetType: InstitutionalGraphEvaluationTargetTypeSchema,
  graphWeight: z.number().min(0).max(1),
  uncertaintyPenaltyWeight: z.number().min(0).max(1),
  liveInfluenceMode: z.enum(['observe_only', 'assistive', 'bounded_assistive']),
  reasoning: z.string().min(1),
}).strict();

export const InstitutionalGraphAssistivePolicySchema = z.object({
  schemaVersion: z.literal('institution.graph-assistive-policy.v1').default('institution.graph-assistive-policy.v1'),
  policyId: z.string().min(1),
  evaluationRunRef: z.string().min(1),
  tasks: z.array(InstitutionalGraphAssistivePolicyTaskSchema).default([]),
  globalMode: z.enum(['observe_only', 'assistive', 'bounded_assistive']),
  artifactRefs: z.array(z.string().min(1)).default([]),
  summary: z.string().min(1),
  createdAt: z.string().datetime(),
  updatedAt: z.string().datetime(),
}).strict();

export type InstitutionalGraphAssistivePolicyTask = z.infer<typeof InstitutionalGraphAssistivePolicyTaskSchema>;
export type InstitutionalGraphAssistivePolicy = z.infer<typeof InstitutionalGraphAssistivePolicySchema>;
